#include <stdbool.h>
#include <ti/devices/msp432p4xx/driverlib/driverlib.h>

#include "application.h"
#include "msp.h"

/* Print once every PRINT_EVERY finished conversion sequences.
 * The ADC runs continuously (roughly a thousand sequences per second),
 * so printing every one would flood the console. */
#define PRINT_EVERY 50

/* Written in the interrupt handler and read in main(), so they must be volatile */
static volatile uint16_t joyY[2]; /* [0] = P5.4 (A1), [1] = P5.5 (A0) */
static volatile bool newData = false;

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

    /* Everything is configured: allow interrupts */
    Interrupt_enableMaster();
}

int main(void) {
    _hwInit();
    start_engine();

    while (1) {
        /* Sleep until an interrupt wakes the CPU, then continue here */
        PCM_gotoLPM0();

        if (newData) {
            newData = false;

            uint16_t y1 = joyY[0];
            uint16_t y2 = joyY[1];

            /* raw 0..16383 -> millivolts, integer maths (no float printf needed) */
            unsigned long mv1 = ((unsigned long)y1 * 3300UL) / 16383UL;
            unsigned long mv2 = ((unsigned long)y2 * 3300UL) / 16383UL;

            printf("Y1 raw=%5u (%4lu mV)   Y2 raw=%5u (%4lu mV)\n", y1, mv1, y2, mv2);
        }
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
        joyY[0] = ADC14_getResult(ADC_MEM0);
        joyY[1] = ADC14_getResult(ADC_MEM1);

        float_t v = (joyY[0] - 8192) / 8192.0;
        compute_gas(v);

        // if (++count >= PRINT_EVERY) {
        //     count = 0;
        //     newData = true;
        // }
    }
}
