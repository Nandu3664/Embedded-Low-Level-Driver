/*
 * stm32f446xx_spi_driver.h
 *
 *  Created on: Nov 10, 2026
 *      Author: Nandkishor
 */

#ifndef INC_STM32F446XX_SPI_DRIVER_H_
#define INC_STM32F446XX_SPI_DRIVER_H_

#include "stm32f446xx.h"
#include <string.h>

/*
 * Configuration structure for SPIx peripheral
 */
typedef struct
{
    uint8_t SPI_DeviceMode;   // Master or Slave mode
    uint8_t SPI_BusConfig;    // SPI bus configuration
                               // Full Duplex, Half Duplex, Simplex RX only
    uint8_t SPI_SclkSpeed;    // SPI serial clock speed (baud rate)
    uint8_t SPI_DFF;          // Data Frame Format
                               // 8-bit or 16-bit data frame
    uint8_t SPI_CPOL;         // Clock Polarity
                               // 0 = Clock idle low
                               // 1 = Clock idle high
    uint8_t SPI_CPHA;         // Clock Phase
                               // Determines data sampling edge

    uint8_t SPI_SSM;          // Software Slave Management
                               // Enable or disable software control of NSS

} SPI_Config_t;


/*
 * Handle structure for SPIx peripheral
 */
typedef struct
{
    SPI_RegDef_t *pSPIx;      /* Holds the base address of SPI peripheral
                                 such as SPI1, SPI2, SPI3 */
    SPI_Config_t SPIConfig;   /* Holds SPI configuration settings */

    uint8_t *pTxBUffer;
    uint8_t *pRxBUffer;
    uint32_t TxLen;
    uint32_t RxLen;
    uint8_t TxState;
    uint8_t RxState;
} SPI_Handle_t;

/*
 * @SPI_DEVICE Mode
 * */

#define SPI_DEVICE_MODE_MASTER   1
#define SPI_DEVICE_MODE_SLAVE    0

/*
 * @SPI_Bus_Config
 * */
#define SPI_BUS_CONFIG_FD               1
#define SPI_BUS_CONFIG_HD               2
#define SPI_BUS_CONFIG_SIMPLEX_RXONLY   3

/*
 * @SPI_SclkSpeed
 * */
#define SPI_SCLK_SPEED_DIV2            0
#define SPI_SCLK_SPEED_DIV4            1
#define SPI_SCLK_SPEED_DIV8            2
#define SPI_SCLK_SPEED_DIV16           3
#define SPI_SCLK_SPEED_DIV32           4
#define SPI_SCLK_SPEED_DIV64           5
#define SPI_SCLK_SPEED_DIV128          6
#define SPI_SCLK_SPEED_DIV256          7


/*
 * @SPI_DFF*/
#define SPI_DFF_8BITS                 0
#define SPI_DFF_16BITS                1

/*
 * @CPOL
 * */
#define SPI_CPOL_HIGH                 1
#define SPI_CPOL_LOW                  0

/*
 * @CPHA
 * */
#define SPI_CPHA_HIGH                 1
#define SPI_CPHA_LOW                  0


/**
 * @SPI_SSM
 */

#define SPI_SSM_ENABLE                  1
#define SPI_SSM_DISABLE                 0

/*
 * SPI related status flags sefinitions*/
#define SPI_TXE_FLAG                    (1 << SPI_SR_TXE)
#define SPI_RXNE_FLAG                   (1 << SPI_SR_RXNE)
#define SPI_BUSY_FLAG                   (1 << SPI_SR_BSY)

//Possible SPI Application States
#define SPI_READY                       0
#define SPI_BUST_IN_RX                  1
#define SPI_BUST_IN_TX                  2

/*
 * Possible SPI Application Events*/
#define SPI_EVENT_TX_CMPLT              1
#define SPI_EVENT_RX_CMPLT              2
#define SPI_EVENT_OVR_ERR               3
#define SPI_EVENT_CRC_ERR               4

/*peripheral Clock Setup*/
void SPI_PeriClockControl(SPI_RegDef_t *pSPIx , uint8_t EnorDi);

/*INIT and De-init*/
void SPI_Init(SPI_Handle_t *pSPIandle);
void SPI_DeInit(SPI_RegDef_t *pSPIx);

/*
 * Data Send and Recieve
 */
void SPI_SendData(SPI_RegDef_t *pSPIx , uint8_t *pTxBuffer , uint32_t Len);
void SPI_RecieveData(SPI_RegDef_t *pSPIx , uint8_t *pTxBuffer , uint32_t Len);

uint8_t SPI_SendData_IT(SPI_Handle_t *pSPIHandle , uint8_t *pTxBuffer , uint32_t Len);
uint8_t SPI_RecieveData_IT(SPI_Handle_t *pSPIHandle , uint8_t *pTxBuffer , uint32_t Len);

/*
 * IRQ Configuration and ISR handling
 * */

void SPI_IRQITConfig(uint8_t IRQNumber , uint8_t EnorDi );
void SPI_IRQPriorityConfig(uint8_t IRQNumber , uint32_t IRQPriority);
void SPI_IRQHandling(SPI_Handle_t *pHandle);

/*Other peripheral Control API's*/
void SPI_PeripheralControl(SPI_RegDef_t *pSPIx , uint8_t EnorDi);
void SPI_SSIConfig(SPI_RegDef_t *pSPIx , uint8_t EnorDi);
void SPI_SSOEConfig(SPI_RegDef_t *pSPIx , uint8_t EnorDi);
uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx, uint32_t FlagName);
void SPI_ClearOVRFlag(SPI_RegDef_t *pSPIx);
void SPI_Close_Transmission(SPI_Handle_t *pHandle);
void SPI_Close_Reception(SPI_Handle_t *pHandle);

/*
 * Application callback
 * */
void SPI_ApplicationEventCallback(SPI_Handle_t *pHandle , uint8_t Appevent);

#endif /* INC_STM32F446XX_SPI_DRIVER_H_ */
