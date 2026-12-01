
/*
 * stm32f446xx_i2c_driver.h
 *
 *  Created on: NOV 21, 2026
 *      Author: Nandkishor
 *
 *  Description:
 *      Header file for the STM32F407 I2C peripheral driver.
 *      Contains configuration structures, handle structures,
 *      macros, status flags, application events, and function
 *      declarations required to configure and operate the I2C
 *      peripheral in master and slave modes.
 */

#ifndef INC_STM32F407XX_I2C_DRIVER_H_
#define INC_STM32F407XX_I2C_DRIVER_H_

#include "stm32f446xx.h"
#include <string.h>

/*
 * =========================================================================================
 *                         I2C CONFIGURATION STRUCTURE
 * =========================================================================================
 */

/*
 * @I2C_Config_t
 *
 * Configuration structure for the I2C peripheral.
 * Stores the settings required to initialize an I2C peripheral.
 *
 * Members:
 * @I2C_SCLSpeed       : Specifies the I2C clock speed (SCL frequency).
 * @I2C_DeviceAddress : Specifies the device address used in slave mode.
 * @I2C_AckControl    : Enables or disables acknowledgment (ACK).
 * @I2C_FMDutyCycle   : Selects the duty cycle for Fast Mode operation.
 */
typedef struct
{
    uint32_t I2C_SCLSpeed;
    uint8_t  I2C_DeviceAddress;
    uint8_t  I2C_AckControl;
    uint8_t  I2C_FMDutyCycle;

} I2C_Config_t;


/*
 * =========================================================================================
 *                         I2C HANDLE STRUCTURE
 * =========================================================================================
 */

/*
 * @I2C_Handle_t
 *
 * Handle structure for the I2C peripheral.
 * Maintains peripheral configuration and communication-related
 * information during data transmission and reception.
 *
 * Members:
 * @pI2Cx        : Holds the base address of the I2C peripheral.
 * @I2C_Config   : Stores the I2C configuration settings.
 * @pTxBuffer    : Holds the address of the application transmit buffer.
 * @pRxBuffer    : Holds the address of the application receive buffer.
 * @TxLen        : Stores the remaining transmit data length.
 * @RxLen        : Stores the remaining receive data length.
 * @TxRxState    : Indicates the current I2C communication state.
 * @DevAddr      : Stores the target slave/device address.
 * @RxSize       : Stores the total receive data size.
 * @Sr           : Indicates whether repeated START is required.
 */
typedef struct
{
    I2C_RegDef_t  *pI2Cx;
    I2C_Config_t  I2C_Config;

    uint8_t       *pTxBuffer;
    uint8_t       *pRxBuffer;

    uint32_t      TxLen;
    uint32_t      RxLen;

    uint8_t       TxRxState;
    uint8_t       DevAddr;

    uint32_t      RxSize;
    uint8_t       Sr;

} I2C_Handle_t;


/*
 * =========================================================================================
 *                         I2C APPLICATION STATES
 * =========================================================================================
 */

/*
 * @TxRxState
 *
 * Defines the current communication state of the I2C peripheral.
 */
#define I2C_READY                   0   /* I2C peripheral is ready for communication */
#define I2C_BUSY_IN_RX              1   /* I2C peripheral is busy receiving data */
#define I2C_BUSY_IN_TX              2   /* I2C peripheral is busy transmitting data */


/*
 * =========================================================================================
 *                         I2C CLOCK SPEED CONFIGURATION
 * =========================================================================================
 */

/*
 * @I2C_SCLSpeed
 *
 * Defines the supported I2C SCL clock frequencies.
 */
#define I2C_SCL_SPEED_SM            100000  /* Standard Mode: 100 kHz */
#define I2C_SCL_SPEED_FM4K          400000  /* Fast Mode: 400 kHz */
#define I2C_SCL_SPEED_FM2K          200000  /* Fast Mode: 200 kHz */


/*
 * =========================================================================================
 *                         I2C ACKNOWLEDGMENT CONFIGURATION
 * =========================================================================================
 */

/*
 * @I2C_AckControl
 *
 * Controls whether the I2C peripheral generates an acknowledgment (ACK)
 * after receiving a data byte.
 */
#define I2C_ACK_ENABLE              1   /* Enable ACK generation */
#define I2C_ACK_DISABLE             0   /* Disable ACK generation */


/*
 * =========================================================================================
 *                         I2C FAST MODE DUTY CYCLE CONFIGURATION
 * =========================================================================================
 */

/*
 * @I2C_FMDutyCycle
 *
 * Selects the SCL clock duty cycle during Fast Mode operation.
 */
#define I2C_FM_DUTY_2               0   /* Tlow/Thigh = 2 */
#define I2C_FM_DUTY_16_9            1   /* Tlow/Thigh = 16/9 */


/*
 * =========================================================================================
 *                         I2C STATUS FLAG DEFINITIONS
 * =========================================================================================
 */

/*
 * Defines masks for the important I2C status flags.
 * These flags are used to monitor the peripheral status during
 * transmission, reception, and error handling.
 *
 * The corresponding bit positions are defined in the device header file.
 */
#define I2C_FLAG_TXE                (1 << I2C_SR1_TXE)       /* Transmit data register empty */
#define I2C_FLAG_RXNE               (1 << I2C_SR1_RXNE)      /* Receive data register not empty */
#define I2C_FLAG_SB                 (1 << I2C_SR1_SB)        /* START bit generated */
#define I2C_FLAG_OVR                (1 << I2C_SR1_OVR)       /* Overrun error */
#define I2C_FLAG_AF                 (1 << I2C_SR1_AF)        /* Acknowledge failure */
#define I2C_FLAG_ARLO               (1 << I2C_SR1_ARLO)      /* Arbitration lost */
#define I2C_FLAG_BERR               (1 << I2C_SR1_BERR)      /* Bus error */
#define I2C_FLAG_STOPF              (1 << I2C_SR1_STOPF)     /* STOP detection flag */
#define I2C_FLAG_ADD10              (1 << I2C_SR1_ADD10)     /* 10-bit header sent */
#define I2C_FLAG_BTF                (1 << I2C_SR1_BTF)       /* Byte transfer finished */
#define I2C_FLAG_ADDR               (1 << I2C_SR1_ADDR)      /* Address sent/matched */
#define I2C_FLAG_TIMEOUT            (1 << I2C_SR1_TIMEOUT)   /* Timeout error */


/*
 * Software reset-state definitions for peripheral control.
 */
#define I2C_DISABLE_SR              RESET
#define I2C_ENABLE_SR               SET


/*
 * =========================================================================================
 *                         I2C APPLICATION EVENT DEFINITIONS
 * =========================================================================================
 */

/*
 * Defines the application events passed to the
 * I2C_ApplicationEventCallback() function.
 *
 * These events notify the application about transmission,
 * reception, STOP conditions, data requests, and communication errors.
 */
#define I2C_EV_TX_CMPLT             0   /* Transmission completed */
#define I2C_EV_RX_CMPLT             1   /* Reception completed */
#define I2C_EV_STOP                 2   /* STOP condition detected */

#define I2C_ERROR_BERR              3   /* Bus error */
#define I2C_ERROR_ARLO              4   /* Arbitration lost error */
#define I2C_ERROR_AF                5   /* Acknowledge failure error */
#define I2C_ERROR_OVR               6   /* Overrun error */
#define I2C_ERROR_TIMEOUT           7   /* Timeout error */

#define I2C_EV_DATA_REQ             8   /* Application needs to provide data */
#define I2C_EV_DATA_RCV             9   /* Data received and ready for application */


/*
 * =========================================================================================
 *                         APIs SUPPORTED BY THIS DRIVER
 * =========================================================================================
 */

/*
 * 1. Peripheral Clock Control
 *
 * Enables or disables the clock supplied to the selected I2C peripheral.
 */
void I2C_PeriClockControl(I2C_RegDef_t *pI2Cx, uint8_t EnorDi);


/*
 * 2. Initialization and De-initialization
 *
 * Initializes the I2C peripheral using the configuration provided
 * through the I2C handle structure.
 *
 * Deinitializes the selected I2C peripheral by resetting its registers.
 */
void I2C_Init(I2C_Handle_t *pI2CHandle);
void I2C_DeInit(I2C_RegDef_t *pI2Cx);


/*
 * 3. Master Data Transmission and Reception
 *
 * Blocking APIs:
 * The CPU waits until the requested data transfer is completed.
 *
 * Interrupt-based APIs:
 * Data transfer is handled using interrupts, allowing the CPU
 * to perform other tasks while communication is in progress.
 *
 * Sr:
 * Controls whether a repeated START condition is generated
 * instead of terminating the current communication with STOP.
 */
void I2C_MasterSendData(I2C_Handle_t *pI2CHandle,
                        uint8_t *pTxbuffer,
                        uint32_t Len,
                        uint8_t SlaveAddr,
                        uint8_t Sr);

void I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle,
                           uint8_t *pRxBuffer,
                           uint8_t Len,
                           uint8_t SlaveAddr,
                           uint8_t Sr);

uint8_t I2C_MasterSendDataIT(I2C_Handle_t *pI2CHandle,
                             uint8_t *pTxbuffer,
                             uint32_t Len,
                             uint8_t SlaveAddr,
                             uint8_t Sr);

uint8_t I2C_MasterReceiveDataIT(I2C_Handle_t *pI2CHandle,
                                uint8_t *pRxBuffer,
                                uint8_t Len,
                                uint8_t SlaveAddr,
                                uint8_t Sr);


/*
 * 4. Communication Closing APIs
 *
 * Closes an ongoing transmit or receive operation and releases
 * the communication-related resources maintained in the handle.
 */
void I2C_CloseReceiveData(I2C_Handle_t *pI2CHandle);
void I2C_CloseSendData(I2C_Handle_t *pI2CHandle);


/*
 * 5. Slave Data Transmission and Reception
 *
 * Slave-side APIs used to transmit or receive a single byte
 * through the I2C data register.
 */
void I2C_SlaveSendData(I2C_RegDef_t *pI2C, uint8_t data);
uint8_t I2C_SlaveReceiveData(I2C_RegDef_t *pI2C);


/*
 * 6. Interrupt Configuration and Handling
 *
 * Configures NVIC interrupt enable/disable settings and priorities.
 *
 * Event IRQ Handler:
 * Handles I2C communication events such as START, address matching,
 * data transmission, and data reception.
 *
 * Error IRQ Handler:
 * Handles I2C communication errors such as bus error,
 * arbitration loss, acknowledge failure, and overrun.
 */
void I2C_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi);
void I2C_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);

void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle);
void I2C_ER_IRQHandling(I2C_Handle_t *pI2CHandle);


/*
 * 7. Other Peripheral Control APIs
 *
 * I2C_PeripheralControl:
 * Enables or disables the I2C peripheral.
 *
 * I2C_GetFlagStatus:
 * Checks whether a specified I2C status flag is SET or RESET.
 *
 * I2C_ManageAcking:
 * Enables or disables acknowledgment generation.
 *
 * I2C_GenerateStopCondition:
 * Generates a STOP condition on the I2C bus.
 *
 * I2C_SlaveEnableDisableCallbackEvents:
 * Enables or disables slave callback-related event interrupts.
 */
void I2C_PeripheralControl(I2C_RegDef_t *pI2Cx, uint8_t EnOrDi);

uint8_t I2C_GetFlagStatus(I2C_RegDef_t *pI2Cx, uint32_t FlagName);

void I2C_ManageAcking(I2C_RegDef_t *pI2Cx, uint8_t EnorDi);

void I2C_GenerateStopCondition(I2C_RegDef_t *pI2Cx);

void I2C_SlaveEnableDisableCallbackEvents(I2C_RegDef_t *pI2Cx,
                                          uint8_t EnorDi);


/*
 * 8. Application Callback
 *
 * Called by the driver to notify the application about I2C events.
 *
 * The application implements this function to handle events such as
 * transmission completion, reception completion, data requests,
 * data reception, and communication errors.
 */
void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle, uint8_t AppEv);


#endif /* INC_STM32F407XX_I2C_DRIVER_H_ */
