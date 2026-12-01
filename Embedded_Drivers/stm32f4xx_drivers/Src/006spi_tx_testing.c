
/*
 * 006spi_tx_testing.c
 *
 * Created on: Nov 11, 2026
 * Author: Nandkishor
 *
 * Description:
 * This program demonstrates basic SPI2 data transmission.
 *
 * STM32F446RE acts as SPI Master and transmits
 * the string "Hello World" through the MOSI pin.
 *
 * SPI communication uses Software Slave Management (SSM).
 */


/* Include STM32F446RE peripheral driver definitions. */
#include "stm32f446xx.h"

/* Required for strlen() function. */
#include <string.h>


/*
 * ============================================================
 * SPI2 GPIO PIN CONFIGURATION
 * ============================================================
 *
 * SPI2 pin mapping:
 *
 * PB14 ---> SPI2_MISO
 * PB15 ---> SPI2_MOSI
 * PB12 ---> SPI2_NSS
 * PB13 ---> SPI2_SCK
 *
 * Alternate Function 5 (AF5) is used for SPI2.
 *
 * Since this program only transmits data, MISO and NSS
 * GPIO pins are not configured.
 *
 * NSS is managed internally using Software Slave Management.
 */


void SPI2_GPIOInits(void)
{
    GPIO_Handle_t SPIPins;

    // Select GPIOB as the port for SPI2 pins.
    SPIPins.pGPIOx = GPIOB;


    // Configure GPIO pins in Alternate Function mode.
    SPIPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;


    // Select Alternate Function 5 for SPI2.
    SPIPins.GPIO_PinConfig.GPIO_PinAltFunMode = 5;


    // Configure output type as Push-Pull.
    SPIPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;


    // Disable internal Pull-up and Pull-down resistors.
    SPIPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;


    // Configure GPIO output speed.
    SPIPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;


    // Configure PB13 as SPI2_SCK.
    SPIPins.GPIO_PinConfig.GPIO_PinNUMber = GPIO_PIN_NO_13;
    GPIO_Init(&SPIPins);


    // Configure PB15 as SPI2_MOSI.
    SPIPins.GPIO_PinConfig.GPIO_PinNUMber = GPIO_PIN_NO_15;
    GPIO_Init(&SPIPins);


    /*
     * MISO is not required because this application
     * only transmits data.
     *
     * SPIPins.GPIO_PinConfig.GPIO_PinNUMber = GPIO_PIN_NO_14;
     * GPIO_Init(&SPIPins);
     */


    /*
     * NSS GPIO pin is not configured because
     * Software Slave Management (SSM) is enabled.
     *
     * NSS is managed internally by the SPI peripheral.
     */

}



/*
 * ============================================================
 * SPI2 PERIPHERAL INITIALIZATION
 * ============================================================
 *
 * SPI Configuration:
 *
 * Bus Configuration : Full Duplex
 * Device Mode       : Master
 * Clock Prescaler   : DIV2
 * Data Frame        : 8-bit
 * Clock Polarity    : CPOL = 0
 * Clock Phase       : CPHA = 0
 * Slave Management  : Software NSS
 *
 * Assuming PCLK1 = 16 MHz:
 *
 * SPI Clock = 16 MHz / 2 = 8 MHz.
 */


void SPI2_Inits(void)
{
    SPI_Handle_t SPI2Handle;


    // Select SPI2 peripheral.
    SPI2Handle.pSPIx = SPI2;


    // Configure SPI in Full Duplex mode.
    SPI2Handle.SPIConfig.SPI_BusConfig = SPI_BUS_CONFIG_FD;


    // Configure STM32 as SPI Master.
    SPI2Handle.SPIConfig.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;


    // Set SPI clock prescaler to DIV2.
    SPI2Handle.SPIConfig.SPI_SclkSpeed = SPI_SCLK_SPEED_DIV2;


    // Configure data frame format as 8 bits.
    SPI2Handle.SPIConfig.SPI_DFF = SPI_DFF_8BITS;


    // Configure clock polarity.
    // SCK remains LOW when SPI is idle.
    SPI2Handle.SPIConfig.SPI_CPOL = SPI_CPOL_LOW;


    // Configure clock phase.
    // Data is captured on the first clock edge.
    SPI2Handle.SPIConfig.SPI_CPHA = SPI_CPHA_LOW;


    // Enable Software Slave Management.
    // NSS pin management is performed by software.
    SPI2Handle.SPIConfig.SPI_SSM = SPI_SSM_ENABLE;


    // Initialize SPI2 using the above configuration.
    SPI_Init(&SPI2Handle);

}



/*
 * ============================================================
 * MAIN FUNCTION
 * ============================================================
 */


int main(void)
{
    // Data to be transmitted through SPI2.
    char user_data[] = "Hello World";


    // Initialize GPIO pins for SPI2 functionality.
    SPI2_GPIOInits();


    // Initialize SPI2 peripheral with configured settings.
    SPI2_Inits();


    /*
     * Set Internal Slave Select (SSI) bit HIGH.
     *
     * Since Software Slave Management (SSM) is enabled,
     * the internal NSS signal is controlled using SSI.
     *
     * In Master mode, setting SSI HIGH keeps the internal
     * NSS signal HIGH and prevents Mode Fault (MODF).
     */
    SPI_SSIConfig(SPI2, ENABLE);


    /*
     * Enable SPI2 peripheral.
     *
     * Setting SPE = 1 enables SPI communication.
     */
    SPI_PeripheralControl(SPI2, ENABLE);


    /*
     * Transmit the complete string through SPI2.
     *
     * user_data is typecast to uint8_t pointer because
     * SPI_SendData() expects a pointer to 8-bit data.
     *
     * strlen() calculates the number of characters
     * excluding the terminating NULL character.
     *
     * "Hello World" contains 11 characters.
     */
    SPI_SendData(SPI2, (uint8_t*)user_data, strlen(user_data));


    /*
     * Wait until SPI transmission is completely finished.
     *
     * BSY = 1 : SPI peripheral is busy transmitting.
     * BSY = 0 : SPI peripheral has completed transmission.
     */
    while(SPI_GetFlagStatus(SPI2, SPI_BUSY_FLAG));


    /*
     * Disable SPI2 peripheral after transmission.
     *
     * Setting SPE = 0 disables SPI communication.
     */
    SPI_PeripheralControl(SPI2, DISABLE);


    // Keep the microcontroller running indefinitely.
    while(1);


    return 0;
}
