
/*
 * stm32f407xx_i2c_driver.c
 *
 * I2C peripheral driver implementation for STM32F407xx.
 *
 * This file contains:
 * 1. I2C peripheral clock and control functions.
 * 2. I2C initialization and configuration.
 * 3. Master-mode polling-based data transmission and reception.
 * 4. NVIC interrupt configuration.
 * 5. Interrupt-based master transmission and reception.
 * 6. I2C event and error interrupt handlers.
 * 7. Slave-mode data handling functions.
 *
 * Author: Nandkishor
 * Created on: NOV 21, 2026
 */

#include "stm32f407xx_i2c_driver.h"


/******************************************************************************
 *                         PRIVATE FUNCTION DECLARATIONS
 *
 * These functions are declared static because they are internal helper
 * functions. They are used only within this source file.
 ******************************************************************************/

static void I2C_GenerateStartCondition(I2C_RegDef_t *pI2Cx);
static void I2C_ExecuteAddressPhaseWrite(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr);
static void I2C_ExecuteAddressPhaseRead(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr);
static void I2C_ClearADDRFlag(I2C_Handle_t *pI2CHandle);

static void I2C_MasterHandleRXNEInterrupt(I2C_Handle_t *pI2CHandle);
static void I2C_MasterHandleTXEInterrupt(I2C_Handle_t *pI2CHandle);


/******************************************************************************
 *                         PRIVATE HELPER FUNCTIONS
 ******************************************************************************/

/*
 * @fn          I2C_GenerateStartCondition
 *
 * @brief       Generates the START condition on the I2C bus.
 *
 * @param[in]   pI2Cx - Pointer to the I2C peripheral register structure.
 *
 * @return      None
 *
 * @details     Setting the START bit in CR1 makes the I2C peripheral
 *              generate a START condition on the bus.
 *
 *              A START condition indicates the beginning of an I2C
 *              communication transaction.
 */
static void I2C_GenerateStartCondition(I2C_RegDef_t *pI2Cx)
{
    pI2Cx->CR1 |= (1 << I2C_CR1_START);
}


/*
 * @fn          I2C_ExecuteAddressPhaseWrite
 *
 * @brief       Sends the slave address with the write bit.
 *
 * @param[in]   pI2Cx     - Pointer to the I2C peripheral.
 * @param[in]   SlaveAddr - 7-bit slave address.
 *
 * @return      None
 *
 * @details     In I2C communication, the address byte contains:
 *
 *              Bit 7 to Bit 1 : 7-bit slave address
 *              Bit 0          : R/W bit
 *
 *              R/W = 0 indicates a write operation.
 *
 *              The address is shifted left by one position to make
 *              space for the R/W bit. The R/W bit is cleared and
 *              the resulting byte is written to the data register.
 */
static void I2C_ExecuteAddressPhaseWrite(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr)
{
    SlaveAddr = SlaveAddr << 1;
    SlaveAddr &= ~(1);       // Clear R/W bit: 0 = Write.

    pI2Cx->DR = SlaveAddr;
}


/*
 * @fn          I2C_ExecuteAddressPhaseRead
 *
 * @brief       Sends the slave address with the read bit.
 *
 * @param[in]   pI2Cx     - Pointer to the I2C peripheral.
 * @param[in]   SlaveAddr - 7-bit slave address.
 *
 * @return      None
 *
 * @details     The slave address is shifted left by one position.
 *              The R/W bit is then set to 1 to request data from
 *              the slave.
 *
 *              The address byte is written to the data register.
 */
static void I2C_ExecuteAddressPhaseRead(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr)
{
    SlaveAddr = SlaveAddr << 1;
    SlaveAddr |= 1;          // Set R/W bit: 1 = Read.

    pI2Cx->DR = SlaveAddr;
}


/*
 * @fn          I2C_ClearADDRFlag
 *
 * @brief       Clears the ADDR flag using the required register-read sequence.
 *
 * @param[in]   pI2CHandle - Pointer to the I2C handle structure.
 *
 * @return      None
 *
 * @details     On STM32F4, the ADDR flag is cleared by reading SR1
 *              followed by reading SR2.
 *
 *              Special handling is required when the master receives
 *              only one byte:
 *              1. Disable ACK before clearing ADDR.
 *              2. Read SR1.
 *              3. Read SR2.
 *
 *              The dummy variable stores the register values so that
 *              the required read sequence is performed.
 */
static void I2C_ClearADDRFlag(I2C_Handle_t *pI2CHandle)
{
    uint32_t dummy_read;

    // Check whether the I2C peripheral is operating in master mode.
    if (pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_MSL))
    {
        // Master mode.
        if (pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
        {
            if (pI2CHandle->RxSize == 1)
            {
                // Disable ACK before clearing ADDR for single-byte reception.
                I2C_ManageAcking(pI2CHandle->pI2Cx, DISABLE);

                // Clear ADDR: read SR1 followed by SR2.
                dummy_read = pI2CHandle->pI2Cx->SR1;
                dummy_read = pI2CHandle->pI2Cx->SR2;
                (void)dummy_read;
            }
        }
        else
        {
            // Clear ADDR for master transmission or other master operations.
            dummy_read = pI2CHandle->pI2Cx->SR1;
            dummy_read = pI2CHandle->pI2Cx->SR2;
            (void)dummy_read;
        }
    }
    else
    {
        // Slave mode: clear ADDR using the same SR1-then-SR2 sequence.
        dummy_read = pI2CHandle->pI2Cx->SR1;
        dummy_read = pI2CHandle->pI2Cx->SR2;
        (void)dummy_read;
    }
}


/******************************************************************************
 *                         I2C CONTROL FUNCTIONS
 ******************************************************************************/

/*
 * @fn          I2C_GenerateStopCondition
 *
 * @brief       Generates a STOP condition on the I2C bus.
 *
 * @param[in]   pI2Cx - Pointer to the I2C peripheral.
 *
 * @return      None
 *
 * @details     Setting the STOP bit in CR1 requests the I2C peripheral
 *              to generate a STOP condition.
 *
 *              A STOP condition indicates the end of an I2C transaction.
 */
void I2C_GenerateStopCondition(I2C_RegDef_t *pI2Cx)
{
    pI2Cx->CR1 |= (1 << I2C_CR1_STOP);
}


/*
 * @fn          I2C_SlaveEnableDisableCallbackEvents
 *
 * @brief       Enables or disables I2C event, buffer and error interrupts.
 *
 * @param[in]   pI2Cx  - Pointer to the I2C peripheral.
 * @param[in]   EnorDi - ENABLE or DISABLE.
 *
 * @return      None
 *
 * @details     Three interrupt-enable bits are controlled:
 *
 *              ITEVTEN - Event interrupt enable.
 *              ITBUFEN - Buffer interrupt enable.
 *              ITERREN - Error interrupt enable.
 *
 *              These interrupts are used by the I2C interrupt-handling
 *              mechanism to notify the application about bus events,
 *              data availability and communication errors.
 */
void I2C_SlaveEnableDisableCallbackEvents(I2C_RegDef_t *pI2Cx, uint8_t EnorDi)
{
    if (EnorDi == ENABLE)
    {
        pI2Cx->CR2 |= (1 << I2C_CR2_ITEVTEN);
        pI2Cx->CR2 |= (1 << I2C_CR2_ITBUFEN);
        pI2Cx->CR2 |= (1 << I2C_CR2_ITERREN);
    }
    else
    {
        pI2Cx->CR2 &= ~(1 << I2C_CR2_ITEVTEN);
        pI2Cx->CR2 &= ~(1 << I2C_CR2_ITBUFEN);
        pI2Cx->CR2 &= ~(1 << I2C_CR2_ITERREN);
    }
}


/*
 * @fn          I2C_PeripheralControl
 *
 * @brief       Enables or disables the I2C peripheral.
 *
 * @param[in]   pI2Cx  - Pointer to the I2C peripheral.
 * @param[in]   EnOrDi - ENABLE or DISABLE.
 *
 * @return      None
 *
 * @details     The PE (Peripheral Enable) bit is located in CR1.
 *
 *              PE = 1 : I2C peripheral enabled.
 *              PE = 0 : I2C peripheral disabled.
 */
void I2C_PeripheralControl(I2C_RegDef_t *pI2Cx, uint8_t EnOrDi)
{
    if (EnOrDi == ENABLE)
    {
        pI2Cx->CR1 |= (1 << I2C_CR1_PE);
    }
    else
    {
        pI2Cx->CR1 &= ~(1 << 0);
    }
}


/*
 * @fn          I2C_PeriClockControl
 *
 * @brief       Enables the clock supplied to the selected I2C peripheral.
 *
 * @param[in]   pI2Cx  - Pointer to I2C1, I2C2 or I2C3.
 * @param[in]   EnorDi - ENABLE or DISABLE.
 *
 * @return      None
 *
 * @details     The I2C peripheral clock is supplied through the APB1 bus.
 *              The appropriate RCC clock-enable macro is selected based
 *              on the peripheral address.
 */
void I2C_PeriClockControl(I2C_RegDef_t *pI2Cx, uint8_t EnorDi)
{
    if (EnorDi == ENABLE)
    {
        if (pI2Cx == I2C1)
        {
            I2C1_PCLK_EN();
        }
        else if (pI2Cx == I2C2)
        {
            I2C2_PCLK_EN();
        }
        else if (pI2Cx == I2C3)
        {
            I2C3_PCLK_EN();
        }
    }
    else
    {
        // TODO: Implement peripheral clock disable functionality.
    }
}


/******************************************************************************
 *                         I2C INITIALIZATION
 ******************************************************************************/

/*
 * @fn          I2C_Init
 *
 * @brief       Initializes the I2C peripheral using the configuration
 *              provided in the I2C handle.
 *
 * @param[in]   pI2CHandle - Pointer to the I2C handle and configuration.
 *
 * @return      None
 *
 * @details     This function configures:
 *
 *              1. Peripheral clock.
 *              2. ACK control.
 *              3. APB1 clock frequency field in CR2.
 *              4. Own device address in OAR1.
 *              5. Clock control register (CCR).
 *              6. Maximum rise time register (TRISE).
 *
 *              The CCR and TRISE values depend on the selected I2C
 *              clock speed and fast-mode duty cycle.
 */
void I2C_Init(I2C_Handle_t *pI2CHandle)
{
    uint32_t tempreg = 0;

    // Enable the clock for the selected I2C peripheral.
    I2C_PeriClockControl(pI2CHandle->pI2Cx, ENABLE);

    // Configure ACK control in CR1.
    // ACK = 1 enables acknowledgement of received bytes.
    tempreg |= pI2CHandle->I2C_Config.I2C_AckControl << 10;
    pI2CHandle->pI2Cx->CR1 = tempreg;

    // Configure the FREQ field of CR2.
    // FREQ represents the APB1 peripheral clock frequency in MHz.
    tempreg = 0;
    tempreg |= RCC_GetPCLK1Value() / 1000000U;
    pI2CHandle->pI2Cx->CR2 = (tempreg & 0x3F);

    // Program the device's own address in OAR1.
    tempreg = 0;
    tempreg |= pI2CHandle->I2C_Config.I2C_DeviceAddress << 1;

    // Bit 14 must be kept at 1 for the STM32F4 I2C own-address register.
    tempreg |= (1 << 14);
    pI2CHandle->pI2Cx->OAR1 = tempreg;

    // Configure the Clock Control Register (CCR).
    uint16_t ccr_value = 0;
    tempreg = 0;

    if (pI2CHandle->I2C_Config.I2C_SCLSpeed <= I2C_SCL_SPEED_SM)
    {
        // Standard mode: SCL frequency is PCLK1 / (2 * CCR).
        ccr_value = (RCC_GetPCLK1Value() /
                    (2 * pI2CHandle->I2C_Config.I2C_SCLSpeed));

        tempreg |= (ccr_value & 0xFFF);
    }
    else
    {
        // Fast mode: set F/S bit in CCR.
        tempreg |= (1 << 15);

        // Configure the fast-mode duty-cycle selection.
        tempreg |= (pI2CHandle->I2C_Config.I2C_FMDutyCycle << 14);

        if (pI2CHandle->I2C_Config.I2C_FMDutyCycle == I2C_FM_DUTY_2)
        {
            // Fast mode with duty cycle 2:
            // SCL frequency = PCLK1 / (3 * CCR).
            ccr_value = (RCC_GetPCLK1Value() /
                        (3 * pI2CHandle->I2C_Config.I2C_SCLSpeed));
        }
        else
        {
            // Fast mode with duty cycle 16/9:
            // SCL frequency = PCLK1 / (25 * CCR).
            ccr_value = (RCC_GetPCLK1Value() /
                        (25 * pI2CHandle->I2C_Config.I2C_SCLSpeed));
        }

        tempreg |= (ccr_value & 0xFFF);
    }

    // Write the calculated clock control value into CCR.
    pI2CHandle->pI2Cx->CCR = tempreg;

    // Configure the maximum rise time register (TRISE).
    if (pI2CHandle->I2C_Config.I2C_SCLSpeed <= I2C_SCL_SPEED_SM)
    {
        // Standard mode: maximum rise time is 1000 ns.
        tempreg = (RCC_GetPCLK1Value() / 1000000U) + 1;
    }
    else
    {
        // Fast mode: maximum rise time is 300 ns.
        tempreg = ((RCC_GetPCLK1Value() * 300) / 1000000000U) + 1;
    }

    // TRISE is a 6-bit field.
    pI2CHandle->pI2Cx->TRISE = (tempreg & 0x3F);
}


/*
 * @fn          I2C_DeInit
 *
 * @brief       Deinitializes the selected I2C peripheral.
 *
 * @param[in]   pI2Cx - Pointer to the I2C peripheral.
 *
 * @return      None
 *
 * @note        The function body is currently empty.
 *              Peripheral reset functionality has not yet been implemented.
 */
void I2C_DeInit(I2C_RegDef_t *pI2Cx)
{

}


/*
 * @fn          I2C_GetFlagStatus
 *
 * @brief       Checks whether a selected I2C status flag is set.
 *
 * @param[in]   pI2Cx    - Pointer to the I2C peripheral.
 * @param[in]   FlagName - Mask corresponding to the required status flag.
 *
 * @return      FLAG_SET if the flag is set; otherwise FLAG_RESET.
 *
 * @details     The status flags are read from the SR1 register.
 *              The bitwise AND operation checks only the requested flag.
 */
uint8_t I2C_GetFlagStatus(I2C_RegDef_t *pI2Cx, uint32_t FlagName)
{
    if (pI2Cx->SR1 & FlagName)
    {
        return FLAG_SET;
    }

    return FLAG_RESET;
}


/******************************************************************************
 *                  MASTER MODE - POLLING-BASED COMMUNICATION
 ******************************************************************************/

/*
 * @fn          I2C_MasterSendData
 *
 * @brief       Sends data from the I2C master to a slave using polling.
 *
 * @param[in]   pI2CHandle - Pointer to the I2C handle.
 * @param[in]   pTxbuffer  - Pointer to the data buffer to be transmitted.
 * @param[in]   Len        - Number of bytes to transmit.
 * @param[in]   SlaveAddr  - Address of the target slave.
 * @param[in]   Sr         - Repeated START configuration.
 *
 * @return      None
 *
 * @details     Transmission sequence:
 *
 *              1. Generate START condition.
 *              2. Wait for SB flag.
 *              3. Send slave address with write bit.
 *              4. Wait for ADDR flag.
 *              5. Clear ADDR flag.
 *              6. Send data bytes using TXE flag.
 *              7. Wait for TXE and BTF.
 *              8. Generate STOP if repeated START is disabled.
 *
 *              Polling means the CPU continuously checks status flags
 *              until the required hardware event occurs.
 */
void I2C_MasterSendData(I2C_Handle_t *pI2CHandle,
                        uint8_t *pTxbuffer,
                        uint32_t Len,
                        uint8_t SlaveAddr,
                        uint8_t Sr)
{
    // 1. Generate START condition.
    I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

    // 2. Wait until START generation is completed (SB = 1).
    while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SB));

    // 3. Send the slave address with R/W = 0 (write operation).
    I2C_ExecuteAddressPhaseWrite(pI2CHandle->pI2Cx, SlaveAddr);

    // 4. Wait until the slave address phase is completed (ADDR = 1).
    while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_ADDR));

    // 5. Clear ADDR by reading SR1 followed by SR2.
    I2C_ClearADDRFlag(pI2CHandle);

    // 6. Transmit all bytes in the buffer.
    while (Len > 0)
    {
        // Wait until the data register is empty (TXE = 1).
        while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_TXE));

        // Load the next byte into the data register.
        pI2CHandle->pI2Cx->DR = *pTxbuffer;

        // Move to the next byte and update remaining length.
        pTxbuffer++;
        Len--;
    }

    // 7. Wait until the data register is empty.
    while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_TXE));

    // Wait until byte transfer is finished (BTF = 1).
    while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_BTF));

    // 8. Generate STOP if a repeated START is not requested.
    if (Sr == I2C_DISABLE_SR)
        I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
}


/*
 * @fn          I2C_MasterReceiveData
 *
 * @brief       Receives data from an I2C slave using polling.
 *
 * @param[in]   pI2CHandle - Pointer to the I2C handle.
 * @param[out]  pRxBuffer  - Buffer where received data will be stored.
 * @param[in]   Len        - Number of bytes to receive.
 * @param[in]   SlaveAddr  - Address of the target slave.
 * @param[in]   Sr         - Repeated START configuration.
 *
 * @return      None
 *
 * @details     The function handles single-byte and multi-byte reception
 *              separately because ACK and STOP timing must be controlled
 *              differently for the final received bytes.
 *
 *              RXNE = 1 indicates that received data is available in DR.
 */
void I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle,
                           uint8_t *pRxBuffer,
                           uint8_t Len,
                           uint8_t SlaveAddr,
                           uint8_t Sr)
{
    // 1. Generate START condition.
    I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

    // 2. Wait until START generation is completed (SB = 1).
    while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SB));

    // 3. Send the slave address with R/W = 1 (read operation).
    I2C_ExecuteAddressPhaseRead(pI2CHandle->pI2Cx, SlaveAddr);

    // 4. Wait until the address phase is completed (ADDR = 1).
    while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_ADDR));

    // Reception of a single byte.
    if (Len == 1)
    {
        // Disable ACK because only one byte is required.
        I2C_ManageAcking(pI2CHandle->pI2Cx, I2C_ACK_DISABLE);

        // Clear ADDR flag.
        I2C_ClearADDRFlag(pI2CHandle);

        // Wait until received data is available.
        while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_RXNE));

        // Generate STOP if a repeated START is not requested.
        if (Sr == I2C_DISABLE_SR)
            I2C_GenerateStopCondition(pI2CHandle->pI2Cx);

        // Read the received byte from DR.
        *pRxBuffer = pI2CHandle->pI2Cx->DR;
    }

    // Reception of multiple bytes.
    if (Len > 1)
    {
        // Clear ADDR flag.
        I2C_ClearADDRFlag(pI2CHandle);

        // Receive bytes until all requested bytes have been read.
        for (uint32_t i = Len; i > 0; i--)
        {
            // Wait until received data is available.
            while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_RXNE));

            // When two bytes remain, prepare to receive the final byte.
            if (i == 2)
            {
                // Disable ACK for the final received byte.
                I2C_ManageAcking(pI2CHandle->pI2Cx, I2C_ACK_DISABLE);

                // Generate STOP if a repeated START is not requested.
                if (Sr == I2C_DISABLE_SR)
                    I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
            }

            // Read the received byte from DR into the buffer.
            *pRxBuffer = pI2CHandle->pI2Cx->DR;

            // Move to the next buffer location.
            pRxBuffer++;
        }
    }

    // Re-enable ACK if ACK was enabled in the I2C configuration.
    if (pI2CHandle->I2C_Config.I2C_AckControl == I2C_ACK_ENABLE)
    {
        I2C_ManageAcking(pI2CHandle->pI2Cx, I2C_ACK_ENABLE);
    }
}


/*
 * @fn          I2C_ManageAcking
 *
 * @brief       Enables or disables acknowledgement generation.
 *
 * @param[in]   pI2Cx  - Pointer to the I2C peripheral.
 * @param[in]   EnorDi - I2C_ACK_ENABLE or I2C_ACK_DISABLE.
 *
 * @return      None
 *
 * @details     ACK is controlled by the ACK bit in CR1.
 *
 *              ACK = 1 : Acknowledge received bytes.
 *              ACK = 0 : Do not acknowledge the received byte.
 */
void I2C_ManageAcking(I2C_RegDef_t *pI2Cx, uint8_t EnorDi)
{
    if (EnorDi == I2C_ACK_ENABLE)
    {
        // Enable ACK generation.
        pI2Cx->CR1 |= (1 << I2C_CR1_ACK);
    }
    else
    {
        // Disable ACK generation.
        pI2Cx->CR1 &= ~(1 << I2C_CR1_ACK);
    }
}


/******************************************************************************
 *                         NVIC INTERRUPT CONFIGURATION
 ******************************************************************************/

/*
 * @fn          I2C_IRQInterruptConfig
 *
 * @brief       Enables or disables an interrupt in the NVIC.
 *
 * @param[in]   IRQNumber - IRQ number assigned to the I2C interrupt.
 * @param[in]   EnorDi    - ENABLE or DISABLE.
 *
 * @return      None
 *
 * @details     NVIC interrupt enable registers (ISER) enable interrupts.
 *              NVIC interrupt clear-enable registers (ICER) disable them.
 *
 *              Each NVIC register controls 32 interrupt lines.
 *
 *              Register selection is based on the IRQ number:
 *              IRQ  0-31 : Register 0
 *              IRQ 32-63 : Register 1
 *              IRQ 64-95 : Register 2
 *
 *              NOTE: The existing implementation below is preserved.
 */
void I2C_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi)
{
    if (EnorDi == ENABLE)
    {
        if (IRQNumber <= 31)
        {
            // Enable IRQ using ISER0.
            *NVIC_ISER0 |= (1 << IRQNumber);
        }
        else if (IRQNumber > 31 && IRQNumber < 64)
        {
            // Enable IRQ using ISER1.
            *NVIC_ISER1 |= (1 << (IRQNumber % 32));
        }
        else if (IRQNumber >= 64 && IRQNumber < 96)
        {
            // Enable IRQ using the register for IRQ numbers 64 to 95.
            *NVIC_ISER3 |= (1 << (IRQNumber % 64));
        }
    }
    else
    {
        if (IRQNumber <= 31)
        {
            // Disable IRQ using ICER0.
            *NVIC_ICER0 |= (1 << IRQNumber);
        }
        else if (IRQNumber > 31 && IRQNumber < 64)
        {
            // Disable IRQ using ICER1.
            *NVIC_ICER1 |= (1 << (IRQNumber % 32));
        }
        else if (IRQNumber >= 6 && IRQNumber < 96)
        {
            // Disable IRQ using the register for IRQ numbers 64 to 95.
            *NVIC_ICER3 |= (1 << (IRQNumber % 64));
        }
    }
}


/*
 * @fn          I2C_IRQPriorityConfig
 *
 * @brief       Configures the priority of an I2C interrupt in the NVIC.
 *
 * @param[in]   IRQNumber   - IRQ number whose priority must be configured.
 * @param[in]   IRQPriority - Priority value to be assigned.
 *
 * @return      None
 *
 * @details     Each NVIC priority register contains four 8-bit priority fields.
 *
 *              1. iprx identifies the priority register.
 *              2. iprx_section identifies the 8-bit field inside that register.
 *              3. shift_amount identifies the implemented priority-bit position.
 *
 *              The calculated priority value is written to the appropriate
 *              NVIC priority register.
 */
void I2C_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority)
{
    // Identify the NVIC priority register.
    uint8_t iprx = IRQNumber / 4;

    // Identify the 8-bit priority field within that register.
    uint8_t iprx_section = IRQNumber % 4;

    // Calculate the bit position, considering implemented priority bits.
    uint8_t shift_amount = (8 * iprx_section) + (8 - NO_PR_BITS_IMPLEMENTED);

    // Write the priority value into the selected NVIC priority register.
    *(NVIC_PR_BASE_ADDR + iprx) |= (IRQPriority << shift_amount);
}


/******************************************************************************
 *                 MASTER MODE - INTERRUPT-BASED COMMUNICATION
 ******************************************************************************/

/*
 * @fn          I2C_MasterSendDataIT
 *
 * @brief       Starts an interrupt-based master transmission.
 *
 * @param[in]   pI2CHandle - Pointer to the I2C handle.
 * @param[in]   pTxBuffer  - Pointer to the data buffer.
 * @param[in]   Len        - Number of bytes to transmit.
 * @param[in]   SlaveAddr  - Address of the target slave.
 * @param[in]   Sr         - Repeated START configuration.
 *
 * @return      Previous bus state.
 *
 * @details     Unlike polling-based transmission, this function does not
 *              wait for each hardware event.
 *
 *              It stores the transfer information in the handle structure,
 *              generates START and enables the required I2C interrupts.
 *
 *              The actual transmission continues inside the I2C interrupt
 *              handler when hardware events occur.
 */
uint8_t I2C_MasterSendDataIT(I2C_Handle_t *pI2CHandle,
                             uint8_t *pTxBuffer,
                             uint32_t Len,
                             uint8_t SlaveAddr,
                             uint8_t Sr)
{
    // Save the current bus state before starting a new transfer.
    uint8_t busystate = pI2CHandle->TxRxState;

    // Start a new transfer only when the peripheral is not busy.
    if ((busystate != I2C_BUSY_IN_TX) && (busystate != I2C_BUSY_IN_RX))
    {
        // Store transmission details in the handle.
        pI2CHandle->pTxBuffer = pTxBuffer;
        pI2CHandle->TxLen = Len;
        pI2CHandle->TxRxState = I2C_BUSY_IN_TX;
        pI2CHandle->DevAddr = SlaveAddr;
        pI2CHandle->Sr = Sr;

        // Generate START condition to begin communication.
        I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

        // Enable buffer interrupts.
        pI2CHandle->pI2Cx->CR2 |= (1 << I2C_CR2_ITBUFEN);

        // Enable event interrupts.
        pI2CHandle->pI2Cx->CR2 |= (1 << I2C_CR2_ITEVTEN);

        // Enable error interrupts.
        pI2CHandle->pI2Cx->CR2 |= (1 << I2C_CR2_ITERREN);
    }

    // Return the state that existed before this function was called.
    return busystate;
}


/*
 * @fn          I2C_MasterReceiveDataIT
 *
 * @brief       Starts an interrupt-based master reception.
 *
 * @param[in]   pI2CHandle - Pointer to the I2C handle.
 * @param[out]  pRxBuffer  - Buffer where received data will be stored.
 * @param[in]   Len        - Number of bytes to receive.
 * @param[in]   SlaveAddr  - Address of the target slave.
 * @param[in]   Sr         - Repeated START configuration.
 *
 * @return      Previous bus state.
 *
 * @details     This function prepares the handle for reception and enables
 *              the required interrupts.
 *
 *              The interrupt handler receives bytes and stores them in the
 *              supplied buffer as the hardware generates RXNE events.
 */
uint8_t I2C_MasterReceiveDataIT(I2C_Handle_t *pI2CHandle,
                                uint8_t *pRxBuffer,
                                uint8_t Len,
                                uint8_t SlaveAddr,
                                uint8_t Sr)
{
    // Save the current bus state.
    uint8_t busystate = pI2CHandle->TxRxState;

    // Start reception only if the I2C peripheral is not busy.
    if ((busystate != I2C_BUSY_IN_TX) && (busystate != I2C_BUSY_IN_RX))
    {
        // Store reception details in the handle.
        pI2CHandle->pRxBuffer = pRxBuffer;
        pI2CHandle->RxLen = Len;
        pI2CHandle->TxRxState = I2C_BUSY_IN_RX;
        pI2CHandle->RxSize = Len;
        pI2CHandle->DevAddr = SlaveAddr;
        pI2CHandle->Sr = Sr;

        // Generate START condition to begin communication.
        I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

        // Enable buffer interrupts.
        pI2CHandle->pI2Cx->CR2 |= (1 << I2C_CR2_ITBUFEN);

        // Enable event interrupts.
        pI2CHandle->pI2Cx->CR2 |= (1 << I2C_CR2_ITEVTEN);

        // Enable error interrupts.
        pI2CHandle->pI2Cx->CR2 |= (1 << I2C_CR2_ITERREN);
    }

    // Return the state that existed before this function was called.
    return busystate;
}


/*
 * @fn          I2C_MasterHandleTXEInterrupt
 *
 * @brief       Handles the TXE event during interrupt-based master transmission.
 *
 * @param[in]   pI2CHandle - Pointer to the I2C handle.
 *
 * @return      None
 *
 * @details     TXE (Transmit Data Register Empty) indicates that the data
 *              register can accept another byte.
 *
 *              If bytes remain:
 *              1. Write the next byte to DR.
 *              2. Decrement the remaining transmit length.
 *              3. Move the buffer pointer to the next byte.
 */
static void I2C_MasterHandleTXEInterrupt(I2C_Handle_t *pI2CHandle)
{
    if (pI2CHandle->TxLen > 0)
    {
        // Load the next byte into the I2C data register.
        pI2CHandle->pI2Cx->DR = *(pI2CHandle->pTxBuffer);

        // Update the remaining number of bytes.
        pI2CHandle->TxLen--;

        // Move the pointer to the next byte in the buffer.
        pI2CHandle->pTxBuffer++;
    }
}


/*
 * @fn          I2C_MasterHandleRXNEInterrupt
 *
 * @brief       Handles the RXNE event during interrupt-based master reception.
 *
 * @param[in]   pI2CHandle - Pointer to the I2C handle.
 *
 * @return      None
 *
 * @details     RXNE (Receive Data Register Not Empty) indicates that a
 *              received byte is available in DR.
 *
 *              RxSize stores the original requested receive length.
 *              RxLen stores the number of bytes still to be received.
 *
 *              When reception is complete, the function optionally
 *              generates STOP, resets the receive state and notifies
 *              the application through the callback.
 */
static void I2C_MasterHandleRXNEInterrupt(I2C_Handle_t *pI2CHandle)
{
    // Special handling when only one byte was requested.
    if (pI2CHandle->RxSize == 1)
    {
        // Read the received byte directly into the buffer.
        *pI2CHandle->pRxBuffer = pI2CHandle->pI2Cx->DR;

        // No more bytes remain.
        pI2CHandle->RxLen--;
    }

    // Handling for reception of multiple bytes.
    if (pI2CHandle->RxSize > 1)
    {
        // When two bytes remain, disable ACK for the final byte.
        if (pI2CHandle->RxLen == 2)
        {
            I2C_ManageAcking(pI2CHandle->pI2Cx, DISABLE);
        }

        // Read the received byte into the buffer.
        *pI2CHandle->pRxBuffer = pI2CHandle->pI2Cx->DR;

        // Move to the next buffer position.
        pI2CHandle->pRxBuffer++;

        // Decrease the number of bytes remaining.
        pI2CHandle->RxLen--;
    }

    // Check whether all requested bytes have been received.
    if (pI2CHandle->RxLen == 0)
    {
        // Generate STOP if a repeated START is not requested.
        if (pI2CHandle->Sr == I2C_DISABLE_SR)
            I2C_GenerateStopCondition(pI2CHandle->pI2Cx);

        // Close the reception process and reset the handle state.
        I2C_CloseReceiveData(pI2CHandle);

        // Notify the application that reception is complete.
        I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_RX_CMPLT);
    }
}


/*
 * @fn          I2C_CloseReceiveData
 *
 * @brief       Completes an interrupt-based receive operation and resets
 *              the receive-related handle members.
 *
 * @param[in]   pI2CHandle - Pointer to the I2C handle.
 *
 * @return      None
 *
 * @details     Buffer and event interrupts are disabled.
 *              The receive state and buffer information are reset.
 *              ACK is restored if it was enabled in the configuration.
 */
void I2C_CloseReceiveData(I2C_Handle_t *pI2CHandle)
{
    // Disable buffer interrupts.
    pI2CHandle->pI2Cx->CR2 &= ~(1 << I2C_CR2_ITBUFEN);

    // Disable event interrupts.
    pI2CHandle->pI2Cx->CR2 &= ~(1 << I2C_CR2_ITEVTEN);

    // Mark the I2C peripheral as ready for another operation.
    pI2CHandle->TxRxState = I2C_READY;

    // Clear receive buffer information.
    pI2CHandle->pRxBuffer = NULL;
    pI2CHandle->RxLen = 0;
    pI2CHandle->RxSize = 0;

    // Restore ACK if ACK was enabled in the original configuration.
    if (pI2CHandle->I2C_Config.I2C_AckControl == I2C_ACK_ENABLE)
    {
        I2C_ManageAcking(pI2CHandle->pI2Cx, ENABLE);
    }
}


/*
 * @fn          I2C_CloseSendData
 *
 * @brief       Completes an interrupt-based transmit operation and resets
 *              the transmit-related handle members.
 *
 * @param[in]   pI2CHandle - Pointer to the I2C handle.
 *
 * @return      None
 *
 * @details     Buffer and event interrupts are disabled.
 *              The transmit state and buffer information are reset.
 */
void I2C_CloseSendData(I2C_Handle_t *pI2CHandle)
{
    // Disable buffer interrupts.
    pI2CHandle->pI2Cx->CR2 &= ~(1 << I2C_CR2_ITBUFEN);

    // Disable event interrupts.
    pI2CHandle->pI2Cx->CR2 &= ~(1 << I2C_CR2_ITEVTEN);

    // Mark the I2C peripheral as ready for another operation.
    pI2CHandle->TxRxState = I2C_READY;

    // Clear transmit buffer information.
    pI2CHandle->pTxBuffer = NULL;
    pI2CHandle->TxLen = 0;
}


/******************************************************************************
 *                         SLAVE MODE DATA FUNCTIONS
 ******************************************************************************/

/*
 * @fn          I2C_SlaveSendData
 *
 * @brief       Places one byte of data into the I2C data register.
 *
 * @param[in]   pI2C - Pointer to the I2C peripheral.
 * @param[in]   data - Byte to be transmitted.
 *
 * @return      None
 *
 * @details     The application can use this function when the slave
 *              transmitter is requested to provide data.
 */
void I2C_SlaveSendData(I2C_RegDef_t *pI2C, uint8_t data)
{
    pI2C->DR = data;
}


/*
 * @fn          I2C_SlaveReceiveData
 *
 * @brief       Reads one received byte from the I2C data register.
 *
 * @param[in]   pI2C - Pointer to the I2C peripheral.
 *
 * @return      Received data byte.
 *
 * @details     The received data is read from DR and returned as uint8_t.
 */
uint8_t I2C_SlaveReceiveData(I2C_RegDef_t *pI2C)
{
    return (uint8_t)pI2C->DR;
}


/******************************************************************************
 *                         I2C EVENT INTERRUPT HANDLER
 ******************************************************************************/

/*
 * @fn          I2C_EV_IRQHandling
 *
 * @brief       Handles I2C event interrupts for master and slave modes.
 *
 * @param[in]   pI2CHandle - Pointer to the I2C handle.
 *
 * @return      None
 *
 * @details     This function checks the I2C status flags and handles
 *              the corresponding events.
 *
 *              Event handling includes:
 *
 *              1. SB    - Start condition generated.
 *              2. ADDR  - Address phase completed or own address matched.
 *              3. BTF   - Byte transfer finished.
 *              4. STOPF - STOP condition detected in slave mode.
 *              5. TXE   - Transmit data register empty.
 *              6. RXNE  - Receive data register not empty.
 *
 *              temp1 checks whether event interrupts are enabled.
 *              temp2 checks whether buffer interrupts are enabled.
 *              temp3 stores the status of the event currently being checked.
 */
void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle)
{
    // Temporary variables used to check interrupt enables and status flags.
    uint32_t temp1, temp2, temp3;

    // Check ITEVTEN: event interrupt enable.
    temp1 = pI2CHandle->pI2Cx->CR2 & (1 << I2C_CR2_ITEVTEN);

    // Check ITBUFEN: buffer interrupt enable.
    temp2 = pI2CHandle->pI2Cx->CR2 & (1 << I2C_CR2_ITBUFEN);


    /**************************************************************************
     * 1. SB EVENT - START CONDITION GENERATED
     *
     * SB is relevant in master mode. After START is generated, the master
     * must send the target slave address.
     **************************************************************************/

    temp3 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_SB);

    if (temp1 && temp3)
    {
        // Send the slave address according to the current transfer direction.
        if (pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
        {
            // Master transmission: send address with write bit.
            I2C_ExecuteAddressPhaseWrite(pI2CHandle->pI2Cx,
                                         pI2CHandle->DevAddr);
        }
        else if (pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
        {
            // Master reception: send address with read bit.
            I2C_ExecuteAddressPhaseRead(pI2CHandle->pI2Cx,
                                        pI2CHandle->DevAddr);
        }
    }


    /**************************************************************************
     * 2. ADDR EVENT - ADDRESS PHASE COMPLETED
     *
     * In master mode, the slave address has been transmitted and acknowledged.
     * In slave mode, the master's address matches this device's own address.
     **************************************************************************/

    temp3 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_ADDR);

    if (temp1 && temp3)
    {
        // Clear ADDR using the required SR1-then-SR2 read sequence.
        I2C_ClearADDRFlag(pI2CHandle);
    }


    /**************************************************************************
     * 3. BTF EVENT - BYTE TRANSFER FINISHED
     *
     * In master transmission, BTF indicates that the byte transfer has
     * completed. When TXE is also set and no bytes remain, the transfer
     * can be closed.
     **************************************************************************/

    temp3 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_BTF);

    if (temp1 && temp3)
    {
        if (pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
        {
            // Confirm that the transmit data register is also empty.
            if (pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_TXE))
            {
                // All bytes have been loaded into the peripheral.
                if (pI2CHandle->TxLen == 0)
                {
                    // Generate STOP if a repeated START is not requested.
                    if (pI2CHandle->Sr == I2C_DISABLE_SR)
                        I2C_GenerateStopCondition(pI2CHandle->pI2Cx);

                    // Reset transmit state and disable transfer interrupts.
                    I2C_CloseSendData(pI2CHandle);

                    // Notify the application that transmission is complete.
                    I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_TX_CMPLT);
                }
            }
        }
        else if (pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
        {
            // Receive-side BTF handling is not implemented in this block.
            ;
        }
    }


    /**************************************************************************
     * 4. STOPF EVENT - STOP CONDITION DETECTED
     *
     * STOPF is used in slave mode to detect that the master has generated
     * a STOP condition.
     **************************************************************************/

    temp3 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_STOPF);

    if (temp1 && temp3)
    {
        // STOPF clearing requires the documented SR1-read/CR1-write sequence.
        // The original register operation is retained here.
        pI2CHandle->pI2Cx->CR1 |= 0x0000;

        // Notify the application that a STOP condition was detected.
        I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_STOP);
    }


    /**************************************************************************
     * 5. TXE EVENT - TRANSMIT DATA REGISTER EMPTY
     *
     * TXE indicates that the data register can accept another byte.
     *
     * Master transmitter:
     *     Load the next byte using the master TXE helper.
     *
     * Slave transmitter:
     *     Notify the application that the master is requesting data.
     **************************************************************************/

    temp3 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_TXE);

    if (temp1 && temp2 && temp3)
    {
        // Check whether the peripheral is operating in master mode.
        if (pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_MSL))
        {
            // Master mode: continue transmission if a transmit is active.
            if (pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
            {
                I2C_MasterHandleTXEInterrupt(pI2CHandle);
            }
        }
        else
        {
            // Slave mode: check whether the slave is acting as transmitter.
            if (pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_TRA))
            {
                // Ask the application to provide the next data byte.
                I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_DATA_REQ);
            }
        }
    }


    /**************************************************************************
     * 6. RXNE EVENT - RECEIVE DATA REGISTER NOT EMPTY
     *
     * RXNE indicates that a received byte is available in DR.
     *
     * Master receiver:
     *     Read the received byte using the master RXNE helper.
     *
     * Slave receiver:
     *     Notify the application that data has been received.
     **************************************************************************/

    temp3 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_RXNE);

    if (temp1 && temp2 && temp3)
    {
        // Check whether the peripheral is operating in master mode.
        if (pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_MSL))
        {
            // Master mode: handle data reception when receive is active.
            if (pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
            {
                I2C_MasterHandleRXNEInterrupt(pI2CHandle);
            }
        }
        else
        {
            // Slave mode: TRA = 0 indicates that the slave is a receiver.
            if (!(pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_TRA)))
            {
                // Notify the application that received data is available.
                I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_DATA_RCV);
            }
        }
    }
}


/******************************************************************************
 *                         I2C ERROR INTERRUPT HANDLER
 ******************************************************************************/

/*
 * @fn          I2C_ER_IRQHandling
 *
 * @brief       Handles I2C error interrupts and notifies the application.
 *
 * @param[in]   pI2CHandle - Pointer to the I2C handle.
 *
 * @return      None
 *
 * @details     The function first checks whether error interrupts are enabled
 *              through ITERREN in CR2.
 *
 *              It then checks the error flags in SR1:
 *
 *              BERR    - Bus error.
 *              ARLO    - Arbitration lost.
 *              AF      - Acknowledge failure.
 *              OVR     - Overrun or underrun.
 *              TIMEOUT - Timeout error.
 *
 *              When an error is detected, the function attempts to clear
 *              the corresponding flag and calls the application callback
 *              with the appropriate error event.
 */
void I2C_ER_IRQHandling(I2C_Handle_t *pI2CHandle)
{
    uint32_t temp1, temp2;

    // Check whether error interrupts are enabled in CR2.
    temp2 = (pI2CHandle->pI2Cx->CR2) & (1 << I2C_CR2_ITERREN);


    /**************************************************************************
     * BUS ERROR (BERR)
     *
     * A bus error indicates an invalid START or STOP condition on the bus.
     **************************************************************************/

    temp1 = (pI2CHandle->pI2Cx->SR1) & (1 << I2C_SR1_BERR);

    if (temp1 && temp2)
    {
        // Attempt to clear the bus error flag.
        pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_BERR);

        // Notify the application about the bus error.
        I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_BERR);
    }


    /**************************************************************************
     * ARBITRATION LOST (ARLO)
     *
     * This error occurs when a master loses arbitration to another master
     * during multi-master communication.
     **************************************************************************/

    temp1 = (pI2CHandle->pI2Cx->SR1) & (1 << I2C_SR1_ARLO);

    if (temp1 && temp2)
    {
        // Attempt to clear the arbitration-lost flag.
        pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_ARLO);

        // Notify the application about arbitration loss.
        I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_ARLO);
    }


    /**************************************************************************
     * ACKNOWLEDGE FAILURE (AF)
     *
     * This error indicates that an acknowledge was not received when expected.
     **************************************************************************/

    temp1 = (pI2CHandle->pI2Cx->SR1) & (1 << I2C_SR1_AF);

    if (temp1 && temp2)
    {
        // Attempt to clear the acknowledge-failure flag.
        pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_AF);

        // Notify the application about acknowledge failure.
        I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_AF);
    }


    /**************************************************************************
     * OVERRUN / UNDERRUN (OVR)
     *
     * This error can occur when data is not read or written in time.
     **************************************************************************/

    temp1 = (pI2CHandle->pI2Cx->SR1) & (1 << I2C_SR1_OVR);

    if (temp1 && temp2)
    {
        // Attempt to clear the overrun/underrun flag.
        pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_OVR);

        // Notify the application about overrun/underrun.
        I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_OVR);
    }


    /**************************************************************************
     * TIMEOUT ERROR
     *
     * This error indicates that an I2C communication timeout was detected.
     **************************************************************************/

    temp1 = (pI2CHandle->pI2Cx->SR1) & (1 << I2C_SR1_TIMEOUT);

    if (temp1 && temp2)
    {
        // Attempt to clear the timeout flag.
        pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_TIMEOUT);

        // Notify the application about the timeout.
        I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_TIMEOUT);
    }
}
