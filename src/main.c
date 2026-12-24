#include <stdbool.h>
#include <ti/devices/msp432p4xx/driverlib/driverlib.h>

#include "application.h"
#include "msp.h"

#define PHYS_HZ 100

static float dt; /* seconds between ADC interrupts */
static uint32_t decim;
/* Written in the interrupt handler and read in main(), so they must be volatile */
// TODO: not read by main, written and modified in the same handler, why volatile?
static volatile uint16_t joyY[2]; /* [0] = P5.4 (A1), [1] = P5.5 (A0) */

/* Seconds taken by one full sequence of the ADC as currently configured.
   Call after the ADC setup. */
float adc_sequence_period(void) {
    uint32_t ctl0 = ADC14->CTL0;
    uint32_t ctl1 = ADC14->CTL1;

    /* --- ADC clock --- */
    static const uint8_t pdiv_tab[] = {1, 4, 32, 64};                   /* pre divider encoded in 2 bits */
    static const uint32_t sht_tab[] = {4, 8, 16, 32, 64, 96, 128, 192}; /* sample-and-hold cycles */
    static const uint8_t conv_tab[] = {9, 11, 14, 16};                  /* conversion time for 8, 10, 12, 14 bit resolution */

    float src_hz;
    switch ((ctl0 & ADC14_CTL0_SSEL_MASK) >> ADC14_CTL0_SSEL_OFS) {
        case 0:
            src_hz = 25000000.0f;
            break; /* MODOSC, nominal */
        case 1:
            src_hz = 5000000.0f;
            break; /* SYSOSC, nominal */
        case 2:
            src_hz = CS_getACLK();
            break;
        case 3:
            src_hz = CS_getMCLK();
            break;
        case 4:
            src_hz = CS_getSMCLK();
            break;
        default:
            src_hz = CS_getHSMCLK();
            break;
    }
    float pdiv = pdiv_tab[(ctl0 & ADC14_CTL0_PDIV_MASK) >> ADC14_CTL0_PDIV_OFS];
    float div = ((ctl0 & ADC14_CTL0_DIV_MASK) >> ADC14_CTL0_DIV_OFS) + 1; /* divider encoded in 3 bits (÷1, ..., ÷8) */
    float adc_hz = src_hz / pdiv / div;

    /* --- cycles per conversion = sample-and-hold time + conversion time --- */
    /* MEM0..MEM7 use SHT0 (MEM8..MEM23 would use SHT1) */
    float sample_cycles = sht_tab[(ctl0 & ADC14_CTL0_SHT0_MASK) >> ADC14_CTL0_SHT0_OFS];
    float conv_cycles = conv_tab[(ctl1 & ADC14_CTL1_RES_MASK) >> ADC14_CTL1_RES_OFS];

    /* --- conversions per sequence: from the start MEM up to the one flagged EOS --- */
    uint32_t n = 0; /* length of sequence (MEM0, MEM1) */
    uint32_t i = (ctl1 & ADC14_CTL1_CSTARTADD_MASK) >> ADC14_CTL1_CSTARTADD_OFS;
    do {
        n++;
    } while (!(ADC14->MCTL[i++] & ADC14_MCTLN_EOS) && i < 32);

    return n * (sample_cycles + conv_cycles) / adc_hz;
}

void _adcInit(void) {
    /* P5.4 (A1) and P5.5 (A0) switched from GPIO to their analog function */
    GPIO_setAsPeripheralModuleFunctionInputPin(GPIO_PORT_P5,
                                               GPIO_PIN4 | GPIO_PIN5, GPIO_TERTIARY_MODULE_FUNCTION);

    /* ADC clock: internal ADC oscillator divided by 64, then by 8 */
    ADC14_enableModule();
    ADC14_initModule(ADC_CLOCKSOURCE_ADCOSC, ADC_PREDIVIDER_64, ADC_DIVIDER_8, 0);

    /* Sequence of two conversions (MEM0 then MEM1), repeated forever */
    ADC14_configureMultiSequenceMode(ADC_MEM0, ADC_MEM1, true);

    /* Reference = supply voltage (AVCC = 3.3 V) and ground, so 0..16383 = 0..3.3 V */
    ADC14_configureConversionMemory(ADC_MEM0, ADC_VREFPOS_AVCC_VREFNEG_VSS,
                                    ADC_INPUT_A1, ADC_NONDIFFERENTIAL_INPUTS);
    ADC14_configureConversionMemory(ADC_MEM1, ADC_VREFPOS_AVCC_VREFNEG_VSS,
                                    ADC_INPUT_A0, ADC_NONDIFFERENTIAL_INPUTS);

    /* Interrupt when MEM1 is done, which is the end of each sequence */
    ADC14_enableInterrupt(ADC_INT1);
    Interrupt_enableInterrupt(INT_ADC14);

    /* The sample timer steps through the sequence by itself */
    ADC14_enableSampleTimer(ADC_AUTOMATIC_ITERATION);

    /* Enable conversions and give the first start trigger */
    ADC14_enableConversion();
    ADC14_toggleConversionTrigger();
}

void _hwInit(void) {
    /* Stop the watchdog and keep interrupts off while configuring */
    WDT_A_holdTimer();
    Interrupt_disableMaster();

    _adcInit();
    dt = adc_sequence_period();
    decim = (uint32_t)(1.0f / (PHYS_HZ * dt));
    if (decim < 1) decim = 1;

    /* Everything is configured: allow interrupts */
    Interrupt_enableMaster();
}

int main(void) {
    _hwInit();
    start_engine();

    while (1) {
        /* Sleep until an interrupt wakes the CPU, then continue here */
        PCM_gotoLPM0();
    }
}

/* Fires each time a sequence ends (ADC_MEM1 finished). Keep it short:
 * it only stores the results. The printing is done in main(). */
void ADC14_IRQHandler(void) {
    static uint16_t count = 0;
    uint64_t status;

    status = ADC14_getEnabledInterruptStatus();
    ADC14_clearInterruptFlag(status);

    if (status & ADC_INT1) {
        if (++count >= decim) {
            count = 0;

            joyY[0] = ADC14_getResult(ADC_MEM0);
            joyY[1] = ADC14_getResult(ADC_MEM1);

            float_t gas = (joyY[0] - 8192) / 8192.0;
            float_t brake = (joyY[1] - 8192) / 8192.0;

            compute_car(gas, brake, decim * dt);
        }
    }
}
