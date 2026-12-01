/*
 * 008_spi_cmd_handling.c
 *
 *  Created on: Nov 21, 2026
 *      Author: Nandkishor

 * Description:
 * This program demonstrates SPI2 data transmission
 * from STM32F446RE to an Arduino using SPI communication.
 *
 * STM32F446RE acts as SPI Master.
 * Arduino acts as SPI Slave.
 *
 * Communication:
 * STM32 (Master)  --->  Arduino (Slave)
 *       MOSI      --->  MOSI
 *       SCK       --->  SCK
 *       NSS       --->  SS
 *       GND       --->  GND
 */

#include "stm32f446xx.h"
#include <string.h>

//Command Codes
#define COMMAND_LED_CTRL       0x50
#define COMMAND_SENSOR_READ    0x51
#define COMMAND_LED_READ       0x52
#define COMMAND_PRINT          0x53
#define COMMAND_ID_READ        0x54

#define LED_ON                 1
#define LED_OFF                0


//arduine analog pins
#define ANALOG_PIN0            0
#define ANALOG_PIN1            1
#define ANALOG_PIN2            2
#define ANALOG_PIN3            3
#define ANALOG_PIN4            4

//arduine led
#define LED_PIN                9
/*
 * ============================================================
 * SPI2 GPIO PIN CONFIGURATION
 * ============================================================
 *
 * SPI2 pin mapping (GPIOB):
 *
 * PB14 ---> SPI2_MISO
 * PB15 ---> SPI2_MOSI
 * PB12 ---> SPI2_NSS
 * PB13 ---> SPI2_SCK
 *
 * Alternate Function (AF5) is selected for SPI2.
 *
 * NOTE:
 * Since this is a TX-only application, MISO is not required.
 */


void SPI2_GPIOInits(void)
{
    GPIO_Handle_t SPIPins;

    // Select GPIOB as the port for SPI2 pins.
    SPIPins.pGPIOx = GPIOB;

    // Configure pins to Alternate Function mode.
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
     * MISO is not required because STM32 only transmits data.
     */
     SPIPins.GPIO_PinConfig.GPIO_PinNUMber = GPIO_PIN_NO_14;
     GPIO_Init(&SPIPins);



    // Configure PB12 as SPI2_NSS (Hardware Slave Select).
    SPIPins.GPIO_PinConfig.GPIO_PinNUMber = GPIO_PIN_NO_12;
    GPIO_Init(&SPIPins);
}



/*
 * ============================================================
 * SPI2 PERIPHERAL INITIALIZATION
 * ============================================================
 *
 * SPI configuration:
 *
 * Bus Configuration : Full Duplex
 * Device Mode       : Master
 * Clock Prescaler   : DIV8
 * Data Frame        : 8-bit
 * Clock Polarity    : CPOL = 0
 * Clock Phase       : CPHA = 0
 * Slave Management  : Hardware NSS
 *
 * SPI2 peripheral clock = 16 MHz (assuming PCLK1 = 16 MHz).
 * SPI clock = 16 MHz / 8 = 2 MHz.
 */


void SPI2_Inits(void)
{
    SPI_Handle_t SPI2Handle;

    // Select SPI2 peripheral.
    SPI2Handle.pSPIx = SPI2;


    // Configure SPI bus in Full Duplex mode.
    SPI2Handle.SPIConfig.SPI_BusConfig = SPI_BUS_CONFIG_FD;


    // Configure STM32 as SPI Master.
    SPI2Handle.SPIConfig.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;


    // Configure SPI clock frequency using DIV8 prescaler.
    SPI2Handle.SPIConfig.SPI_SclkSpeed = SPI_SCLK_SPEED_DIV8;


    // Configure data frame format as 8 bits.
    SPI2Handle.SPIConfig.SPI_DFF = SPI_DFF_8BITS;


    // Configure clock polarity: SCK remains LOW when idle.
    SPI2Handle.SPIConfig.SPI_CPOL = SPI_CPOL_LOW;


    // Configure clock phase: Data is captured on the first clock edge.
    SPI2Handle.SPIConfig.SPI_CPHA = SPI_CPHA_LOW;


    // Disable Software Slave Management.
    // Hardware NSS management is used instead.
    SPI2Handle.SPIConfig.SPI_SSM = SPI_SSM_DISABLE;


    // Initialize SPI2 with the above configuration.
    SPI_Init(&SPI2Handle);
}



/*
 * ============================================================
 * USER BUTTON GPIO INITIALIZATION
 * ============================================================
 *
 * PC13 is connected to the onboard user push button
 * of the NUCLEO-F446RE board.
 *
 * The button is active LOW:
 *
 * Button released : Logic HIGH
 * Button pressed  : Logic LOW
 */


void GPIO_ButtonInit(void)
{
    GPIO_Handle_t GpioBtn;

    // Select GPIOC port.
    GpioBtn.pGPIOx = GPIOC;


    // Select PC13 as the input pin.
    GpioBtn.GPIO_PinConfig.GPIO_PinNUMber = GPIO_PIN_NO_13;


    // Configure PC13 in Input mode.
    GpioBtn.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;


    // Configure GPIO speed.
    GpioBtn.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;


    // No internal Pull-up or Pull-down resistor.
    GpioBtn.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;


    // Initialize PC13.
    GPIO_Init(&GpioBtn);
}



/*
 * ============================================================
 * SIMPLE SOFTWARE DELAY
 * ============================================================
 *
 * Used for button debounce.
 *
 * It provides a small delay after button detection
 * to avoid multiple triggers caused by mechanical bouncing.
 */


void delay(void)
{
    for(uint32_t i = 0; i < 500000 / 2; i++);
}

uint8_t SPI_VerifyResponse(uint8_t ackbyte)
{
   if(ackbyte == 0xF5 )
   {
      //ACK
	   return 1;
   }else
   {
	   //NACK
	  return 0;
   }

}


/*
 * ============================================================
 * MAIN FUNCTION
 * ============================================================
 */


int main(void)
{
   uint8_t dummy_write = 0xff;
   uint8_t dummy_read = 0xff;

    // Initialize onboard user button PC13.
    GPIO_ButtonInit();


    // Initialize GPIO pins required for SPI2.
    SPI2_GPIOInits();


    // Initialize SPI2 peripheral.
    SPI2_Inits();


    /*
     * Enable Hardware Slave Select Output.
     *
     * SSOE = 1 enables the NSS output in Master mode.
     * The NSS pin is controlled by the SPI peripheral.
     *
     * SSI is not required because SSM = 0.
     */
    SPI_SSOEConfig(SPI2, ENABLE);



    while(1)
    {
        /*
         * Wait until the user presses the onboard button.
         *
         * PC13 reads LOW when pressed.
         */
        while(!GPIO_ReadFromInputPin(GPIOC, GPIO_PIN_NO_13));

        // to avoid button de-bouncing realted issues

        delay();

        /*
         * Enable SPI2 peripheral.
         *
         * This enables SPI communication and allows
         * the master to start transmitting data.
         */
        SPI_PeripheralControl(SPI2, ENABLE);

         //1 . CMD_LED_CTRL <pin no(1)>   <value(1)>

        uint8_t commandcode = COMMAND_LED_CTRL;
        uint8_t ackbyte;
        uint8_t args[2];
        SPI_SendData(SPI2 , &commandcode , 1);

        //do dummy read to clear off the RXNE
        SPI_RecieveData(SPI2 , &dummy_read , 1);

        // send some dummy bits (1 byte) to fetch the response from the slave
        SPI_SendData(SPI2 , &dummy_write , 1);

        // read the ack byte received
        SPI_RecieveData(SPI2 , &ackbyte , 1);


        if(SPI_VerifyResponse(ackbyte))
        {
            //send Arguments
        	args[0] = LED_PIN;
        	args[1] = LED_ON;
        	SPI_SendData(SPI2 , args , 2);
        }
        //2.end of COMMOND_LED_CTRL <analog pin number(1)>
        /*
             * Wait until the user presses the onboard button.
             *
             * PC13 reads LOW when pressed.
             */
        while(!GPIO_ReadFromInputPin(GPIOC, GPIO_PIN_NO_13));

        // to avoid button de-bouncing realted issues

        delay();

        commandcode = COMMAND_SENSOR_READ;

        SPI_SendData(SPI2 , &commandcode , 1);

        //do dummy read to clear off the RXNE
        SPI_RecieveData(SPI2 , &dummy_read , 1);

        // send some dummy bits (1 byte) to fetch the response from the slave
        SPI_SendData(SPI2 , &dummy_write , 1);

        // read the ack byte received
        SPI_RecieveData(SPI2 , &ackbyte , 1);


        if(SPI_VerifyResponse(ackbyte))
        {
            //send Arguments
        	args[0] = ANALOG_PIN0;
        	//send arguments
        	SPI_SendData(SPI2 , args , 1);


            //do dummy read to clear off the RXNE
             SPI_RecieveData(SPI2 , &dummy_read , 1);

             //insert some delay so that slave can be ready with the data
              delay();

              // send some dummy bits (1 byte) to fetch the response from the slave
              SPI_SendData(SPI2 , &dummy_write , 1);

              uint8_t analog_read;
              //do dummy read to clear off the RXNE
              SPI_RecieveData(SPI2 , &analog_read , 1);
        }


        /*
         * STEP 4: Wait until SPI communication is complete.
         *
         * BSY = 1 means SPI is still busy.
         * BSY = 0 means SPI transmission is complete.
         */
        while(SPI_GetFlagStatus(SPI2, SPI_BUSY_FLAG));


        /*
         * STEP 5: Disable SPI2 peripheral.
         *
         * Stop SPI communication after completing
         * the current transmission.
         */
        SPI_PeripheralControl(SPI2, DISABLE);

    }


    return 0;
}

__weak void SPI_ApplicationEventCallback(SPI_Handle_t *pHandle , uint8_t Appevent)
{
	// Thies is weak implementation
}
