
/*
 * stm32f446xx_uart_driver.h
 *
 * @file        stm32f446xx_uart_driver.h
 *
 * @brief       Header file for the USART/UART peripheral driver
 *              for STM32F407xx/STM32F446xx microcontrollers.
 *
 * @details     This file contains:
 *              1. USART configuration structure.
 *              2. USART handle structure.
 *              3. Configuration macros for mode, baud rate, parity,
 *                 word length, stop bits and hardware flow control.
 *              4. USART status flag definitions.
 *              5. USART application states and event definitions.
 *              6. Function declarations for USART peripheral operations.
 *
 * Created on:  27-Nov-2026
 * Author:      Nandkishor
 */

#ifndef STM32F446X_UART_DRIVER_H_
#define STM32F446X_UART_DRIVER_H_

#include "stm32f446xx.h"
#include <string.h>


/******************************************************************************
 *                         USART CONFIGURATION STRUCTURE
 ******************************************************************************/

/*
 * @brief Configuration structure for the USART peripheral.
 *
 * @details
 * This structure stores all the configuration parameters required
 * to initialize a USART peripheral.
 *
 * The application fills these members before calling USART_Init().
 */
typedef struct
{
    uint8_t USART_Mode;
    /*
     * Selects the operating mode:
     * USART_MODE_ONLY_TX - Transmitter only.
     * USART_MODE_ONLY_RX - Receiver only.
     * USART_MODE_TXRX    - Transmitter and receiver enabled.
     */

    uint32_t USART_Baud;
    /*
     * Selects the communication baud rate.
     * Example: 9600, 115200, 230400 bits per second.
     */

    uint8_t USART_NoOfStopBits;
    /*
     * Configures the number of stop bits:
     * 1, 0.5, 2 or 1.5 stop bits.
     */

    uint8_t USART_WordLength;
    /*
     * Selects the USART word length:
     * 8-bit or 9-bit word length.
     */

    uint8_t USART_ParityControl;
    /*
     * Enables/disables parity and selects its type:
     * No parity, even parity or odd parity.
     */

    uint8_t USART_HWFlowControl;
    /*
     * Configures hardware flow control:
     * None, CTS, RTS or both CTS and RTS.
     */

} USART_Config_t;


/******************************************************************************
 *                         USART HANDLE STRUCTURE
 ******************************************************************************/

/*
 * @brief Handle structure for the USART peripheral.
 *
 * @details
 * This structure maintains the USART peripheral address,
 * configuration settings and data transfer information.
 *
 * The application creates and initializes this structure
 * before using the USART driver APIs.
 *
 * The driver uses the handle to manage transmission,
 * reception and interrupt-based communication.
 */
typedef struct
{
    USART_RegDef_t *pUSARTx;
    /*
     * Base address of the USART peripheral.
     * Example: USART1, USART2, USART3, UART4, UART5, USART6.
     */

    USART_Config_t USART_Config;
    /*
     * Stores the configuration parameters of the USART peripheral.
     */

    uint8_t *pTxBuffer;
    /*
     * Pointer to the buffer containing data to be transmitted.
     * Used by interrupt-based transmission.
     */

    uint8_t *pRxBuffer;
    /*
     * Pointer to the buffer where received data will be stored.
     * Used by interrupt-based reception.
     */

    uint32_t TxLen;
    /*
     * Number of bytes remaining to be transmitted.
     */

    uint32_t RxLen;
    /*
     * Number of bytes remaining to be received.
     */

    uint8_t TxBusyState;
    /*
     * Maintains the transmission state.
     * Indicates whether transmission is ready or currently busy.
     */

    uint8_t RxBusyState;
    /*
     * Maintains the reception state.
     * Indicates whether reception is ready or currently busy.
     */

} USART_Handle_t;


/******************************************************************************
 *                         USART MODE CONFIGURATION
 ******************************************************************************/

/*
 * @USART_Mode
 *
 * @brief Selects the operating mode of the USART peripheral.
 *
 * USART_MODE_ONLY_TX - Enable transmitter only.
 * USART_MODE_ONLY_RX - Enable receiver only.
 * USART_MODE_TXRX    - Enable both transmitter and receiver.
 */
#define USART_MODE_ONLY_TX     0
#define USART_MODE_ONLY_RX     1
#define USART_MODE_TXRX        2


/******************************************************************************
 *                         USART BAUD RATE CONFIGURATION
 ******************************************************************************/

/*
 * @USART_Baud
 *
 * @brief Standard baud-rate values supported by this driver.
 *
 * @details
 * Baud rate represents the number of signal symbols transmitted
 * per second. For typical asynchronous UART communication,
 * one symbol represents one bit.
 *
 * Both communicating devices should use compatible baud-rate settings.
 */
#define USART_STD_BAUD_1200       1200
#define USART_STD_BAUD_2400       400
#define USART_STD_BAUD_9600       9600
#define USART_STD_BAUD_19200      19200
#define USART_STD_BAUD_38400      38400
#define USART_STD_BAUD_57600      57600
#define USART_STD_BAUD_115200     115200
#define USART_STD_BAUD_230400     230400
#define USART_STD_BAUD_460800     460800
#define USART_STD_BAUD_921600     921600
#define USART_STD_BAUD_2M         2000000
#define SUART_STD_BAUD_3M         3000000


/******************************************************************************
 *                         USART PARITY CONFIGURATION
 ******************************************************************************/

/*
 * @USART_ParityControl
 *
 * @brief Configures parity checking for USART communication.
 *
 * USART_PARITY_DISABLE  - Parity checking disabled.
 * USART_PARITY_EN_EVEN  - Even parity enabled.
 * USART_PARITY_EN_ODD   - Odd parity enabled.
 *
 * @details
 * Parity is an additional bit used for basic error detection.
 *
 * Even parity:
 * The total number of logic-1 bits, including the parity bit,
 * is even.
 *
 * Odd parity:
 * The total number of logic-1 bits, including the parity bit,
 * is odd.
 */
#define USART_PARITY_EN_ODD       2
#define USART_PARITY_EN_EVEN      1
#define USART_PARITY_DISABLE      0


/******************************************************************************
 *                         USART WORD LENGTH CONFIGURATION
 ******************************************************************************/

/*
 * @USART_WordLength
 *
 * @brief Selects the USART data word length.
 *
 * USART_WORDLEN_8BITS - 8-bit word length.
 * USART_WORDLEN_9BITS - 9-bit word length.
 *
 * @note
 * The actual number of application data bits can also depend
 * on whether parity is enabled.
 */
#define USART_WORDLEN_8BITS       0
#define USART_WORDLEN_9BITS       1


/******************************************************************************
 *                         USART STOP BIT CONFIGURATION
 ******************************************************************************/

/*
 * @USART_NoOfStopBits
 *
 * @brief Selects the number of stop bits used in communication.
 *
 * USART_STOPBITS_1   - 1 stop bit.
 * USART_STOPBITS_0_5 - 0.5 stop bit.
 * USART_STOPBITS_2   - 2 stop bits.
 * USART_STOPBITS_1_5 - 1.5 stop bits.
 *
 * @details
 * Stop bits indicate the end of a transmitted frame.
 * Both communicating devices should use compatible frame settings.
 */
#define USART_STOPBITS_1          0
#define USART_STOPBITS_0_5        1
#define USART_STOPBITS_2          2
#define USART_STOPBITS_1_5        3


/******************************************************************************
 *                         USART HARDWARE FLOW CONTROL
 ******************************************************************************/

/*
 * @USART_HWFlowControl
 *
 * @brief Selects the hardware flow-control configuration.
 *
 * USART_HW_FLOW_CTRL_NONE    - No hardware flow control.
 * USART_HW_FLOW_CTRL_CTS     - CTS control enabled.
 * USART_HW_FLOW_CTRL_RTS     - RTS control enabled.
 * USART_HW_FLOW_CTRL_CTS_RTS - Both CTS and RTS enabled.
 *
 * @details
 * Hardware flow control helps manage data transmission between
 * two devices when one device cannot receive data continuously.
 *
 * CTS - Clear To Send:
 *       Used by a device to indicate whether the other device
 *       is allowed to transmit.
 *
 * RTS - Request To Send:
 *       Used to indicate readiness to receive data.
 */
#define USART_HW_FLOW_CTRL_NONE       0
#define USART_HW_FLOW_CTRL_CTS        1
#define USART_HW_FLOW_CTRL_RTS        2
#define USART_HW_FLOW_CTRL_CTS_RTS    3


/******************************************************************************
 *                         USART STATUS FLAGS
 ******************************************************************************/

/*
 * @brief USART status flags.
 *
 * @details
 * These macros represent individual status bits in the USART SR
 * (Status Register).
 *
 * USART_FLAG_TXE:
 * Transmit Data Register Empty.
 * Indicates that the transmit data register is ready for new data.
 *
 * USART_FLAG_RXNE:
 * Read Data Register Not Empty.
 * Indicates that received data is available to be read.
 *
 * USART_FLAG_TC:
 * Transmission Complete.
 * Indicates that the complete frame, including the stop bit,
 * has been transmitted.
 */
#define USART_FLAG_TXE       (1 << USART_SR_TXE)
#define USART_FLAG_RXNE      (1 << USART_SR_RXNE)
#define USART_FLAG_TC        (1 << USART_SR_TC)


/******************************************************************************
 *                         USART APPLICATION STATES
 ******************************************************************************/

/*
 * @brief USART transmission and reception states.
 *
 * USART_READY:
 * Peripheral is available for a new operation.
 *
 * USART_BUSY_IN_RX:
 * Reception is currently in progress.
 *
 * USART_BUSY_IN_TX:
 * Transmission is currently in progress.
 *
 * These states are used by the interrupt-based data transfer
 * functions to track the status of an operation.
 */
#define USART_BUSY_IN_RX     1
#define USART_BUSY_IN_TX     2
#define USART_READY          0


/******************************************************************************
 *                         USART APPLICATION EVENTS
 ******************************************************************************/

/*
 * @brief Application event and error codes.
 *
 * @details
 * These event codes are passed to the application callback function
 * USART_ApplicationEventCallback().
 *
 * The application can use these events to identify the result of
 * a transmission, reception or USART error.
 */

/* Successful communication events. */
#define USART_EVENT_TX_CMPLT     0
#define USART_EVENT_RX_CMPLT     1
#define USART_EVENT_IDLE         2
#define USART_EVENT_CTS          3

/* USART error events. */
#define USART_EVENT_PE           4
#define USART_ERR_FE             5
#define USART_ERR_NE             6
#define USART_ERR_ORE            7

/*
 * USART_EVENT_PE - Parity error.
 * USART_ERR_FE   - Framing error.
 * USART_ERR_NE   - Noise error.
 * USART_ERR_ORE  - Overrun error.
 */


/******************************************************************************
 *                         APIs SUPPORTED BY THIS DRIVER
 *
 * For implementation details, refer to the corresponding functions
 * in stm32f446xx_uart_driver.c.
 ******************************************************************************/


/*
 * Peripheral Clock Setup
 */

/*
 * @brief Enables or disables the clock supplied to the USART peripheral.
 *
 * @param[in] pUSARTx - Pointer to the USART peripheral.
 * @param[in] EnOrDi  - ENABLE or DISABLE.
 */
void USART_PeriClockControl(USART_RegDef_t *pUSARTx, uint8_t EnOrDi);


/*
 * Initialization and Deinitialization
 */

/*
 * @brief Initializes the USART peripheral using the supplied configuration.
 *
 * @param[in] pUSARTHandle - Pointer to the USART handle.
 */
void USART_Init(USART_Handle_t *pUSARTHandle);


/*
 * @brief Deinitializes the selected USART peripheral.
 *
 * @param[in] pUSARTHandle - Pointer to the USART handle.
 */
void USART_DeInit(USART_Handle_t *pUSARTHandle);


/*
 * Data Transmission and Reception
 */

/*
 * @brief Transmits data using polling.
 *
 * @param[in] pUSARTHandle - Pointer to the USART handle.
 * @param[in] pTxBuffer    - Pointer to the transmit data buffer.
 * @param[in] Len          - Number of bytes to transmit.
 */
void USART_SendData(USART_Handle_t *pUSARTHandle,
                    uint8_t *pTxBuffer,
                    uint32_t Len);


/*
 * @brief Receives data using polling.
 *
 * @param[in]  pUSARTHandle - Pointer to the USART handle.
 * @param[out] pRxBuffer    - Buffer to store received data.
 * @param[in]  Len          - Number of bytes to receive.
 */
void USART_ReceiveData(USART_Handle_t *pUSARTHandle,
                       uint8_t *pRxBuffer,
                       uint32_t Len);


/*
 * @brief Starts interrupt-based data transmission.
 *
 * @param[in] pUSARTHandle - Pointer to the USART handle.
 * @param[in] pTxBuffer    - Pointer to the transmit data buffer.
 * @param[in] Len          - Number of bytes to transmit.
 *
 * @return USART transmission state/status.
 */
uint8_t USART_SendDataIT(USART_Handle_t *pUSARTHandle,
                         uint8_t *pTxBuffer,
                         uint32_t Len);


/*
 * @brief Starts interrupt-based data reception.
 *
 * @param[in]  pUSARTHandle - Pointer to the USART handle.
 * @param[out] pRxBuffer    - Buffer to store received data.
 * @param[in]  Len          - Number of bytes to receive.
 *
 * @return USART reception state/status.
 */
uint8_t USART_ReceiveDataIT(USART_Handle_t *pUSARTHandle,
                            uint8_t *pRxBuffer,
                            uint32_t Len);


/*
 * IRQ Configuration and Interrupt Handling
 */

/*
 * @brief Enables or disables a USART interrupt in the NVIC.
 *
 * @param[in] IRQNumber - Interrupt request number.
 * @param[in] EnOrDi    - ENABLE or DISABLE.
 */
void USART_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnOrDi);


/*
 * @brief Configures the priority of a USART interrupt in the NVIC.
 *
 * @param[in] IRQNumber   - Interrupt request number.
 * @param[in] IRQPriority - Priority value.
 */
void USART_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);


/*
 * @brief Handles USART interrupt events and errors.
 *
 * @param[in] pUSARTHandle - Pointer to the USART handle.
 *
 * @details
 * This function is called from the USART interrupt service routine.
 * It checks the USART status and control registers and processes
 * the corresponding interrupt events.
 */
void USART_IRQHandling(USART_Handle_t *pUSARTHandle);


/*
 * Other Peripheral Control APIs
 */

/*
 * @brief Checks the status of a selected USART flag.
 *
 * @param[in] pUSARTx         - Pointer to the USART peripheral.
 * @param[in] StatusFlagName  - Status flag to check.
 *
 * @return Flag status.
 */
uint8_t USART_GetFlagStatus(USART_RegDef_t *pUSARTx,
                            uint8_t StatusFlagName);


/*
 * @brief Clears a selected USART status flag.
 *
 * @param[in] pUSARTx        - Pointer to the USART peripheral.
 * @param[in] StatusFlagName - Status flag to clear.
 */
void USART_ClearFlag(USART_RegDef_t *pUSARTx,
                     uint16_t StatusFlagName);


/*
 * @brief Enables or disables the USART peripheral.
 *
 * @param[in] pUSARTx - Pointer to the USART peripheral.
 * @param[in] EnOrDi  - ENABLE or DISABLE.
 */
void USART_PeripheralControl(USART_RegDef_t *pUSARTx,
                             uint8_t EnOrDi);


/*
 * @brief Configures the baud rate of the USART peripheral.
 *
 * @param[in] pUSARTx  - Pointer to the USART peripheral.
 * @param[in] BaudRate - Desired communication baud rate.
 *
 * @details
 * The baud-rate value is programmed into the USART BRR
 * (Baud Rate Register) based on the peripheral clock frequency.
 */
void USART_SetBaudRate(USART_RegDef_t *pUSARTx,
                       uint32_t BaudRate);


/*
 * Application Callback
 */

/*
 * @brief Notifies the application about USART events and errors.
 *
 * @param[in] pUSARTHandle - Pointer to the USART handle.
 * @param[in] ApEv         - Application event or error code.
 *
 * @details
 * This callback is invoked by the driver when a transmission,
 * reception or error event occurs.
 *
 * The application should provide the callback implementation.
 */
void USART_ApplicationEventCallback(USART_Handle_t *pUSARTHandle,
                                    uint8_t ApEv);


#endif /* STM32F446X_UART_DRIVER_H_ */
