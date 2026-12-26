#include "lcdriver/ILI9488.h"
#include <ti/devices/msp432p4xx/driverlib/driverlib.h>

void main(void) {
    WDT_A_holdTimer();
    Interrupt_disableMaster();

    PCM_setCoreVoltageLevel(PCM_VCORE1); // i must do this in order to use 48MHz

    FlashCtl_setWaitState(FLASH_BANK0,
                          2); // wait for 2 clock cycle while reading flash mem since flash is slower that 48 mhz
    FlashCtl_setWaitState(FLASH_BANK1, 2);

    CS_setDCOCenteredFrequency(CS_DCO_FREQUENCY_48); // 48 to mirror config
    CS_initClockSignal(CS_MCLK, CS_DCOCLK_SELECT, CS_CLOCK_DIVIDER_1);
    CS_initClockSignal(CS_SMCLK, CS_DCOCLK_SELECT, CS_CLOCK_DIVIDER_2); // SPI module ises SMclock

    ILI9488_Init();
    ILI9488_FillRect(0, 0, 20, 20, 0xFF, 0, 0);

    while (1) {
        __no_operation();
    }
}
