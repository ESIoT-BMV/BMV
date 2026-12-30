#ifndef __HAL_MSP432_ILI9488_H_
#define __HAL_MSP432_ILI9488_H_

#include <stdint.h>
#include <ti/devices/msp432p4xx/driverlib/driverlib.h>

// System clock speed (in Hz)
#define LCD_SYSTEM_CLOCK_SPEED 24000000
// SPI clock speed (in Hz)
#define LCD_SPI_CLOCK_SPEED                                                                                            \
    12000000 // se use 12mhz for SPI because the max id 20mhz and we do not ave a int divider to achive that

// Ports from MSP432 connected to LCD
#define LCD_SCK_PORT GPIO_PORT_P1
#define LCD_SCK_PIN_FUNCTION GPIO_PRIMARY_MODULE_FUNCTION
#define LCD_MOSI_PORT GPIO_PORT_P1
#define LCD_MOSI_PIN_FUNCTION GPIO_PRIMARY_MODULE_FUNCTION
#define LCD_RST_PORT GPIO_PORT_P3
#define LCD_CS_PORT GPIO_PORT_P2
#define LCD_DC_PORT GPIO_PORT_P1

// Pins from MSP432 connected to LCD
#define LCD_SCK_PIN GPIO_PIN5
#define LCD_MOSI_PIN GPIO_PIN6
#define LCD_RST_PIN GPIO_PIN0
#define LCD_CS_PIN GPIO_PIN5
#define LCD_DC_PIN GPIO_PIN7

// Definition of USCI base address to be used for SPI communication
#define LCD_EUSCI_BASE EUSCI_B0_BASE

//*****************************************************************************
//
// Prototypes for the globals exported by this driver.
//
//*****************************************************************************
extern void HAL_LCD_writeCommand(uint8_t command);
extern void HAL_LCD_writeData(uint8_t data);
extern void HAL_LCD_PortInit(void);
extern void HAL_LCD_SpiInit(void);

void HAL_LCD_beginDataBurst(void);
void HAL_LCD_endDataBurst(void);
void HAL_LCD_writeDataFast(uint8_t data);

// Custom __delay_cycles() for non CCS Compiler
#if !defined(__TI_ARM__)
#undef __delay_cycles
#define __delay_cycles(x) SysCtlDelay(x)
void SysCtlDelay(uint32_t);
#endif

#define HAL_LCD_delay(x) __delay_cycles((uint32_t)(x) * 48000UL)

#endif /* __HAL_MSP432_ILI9488_H_ */
