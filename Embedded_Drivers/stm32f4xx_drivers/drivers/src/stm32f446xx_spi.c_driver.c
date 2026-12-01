
/*
 * stm32f446xx_spi_driver.c
 *
 * Created on: Nov 10, 2026
 * Author: Nandkishor
 *
 * Description:
 * This file contains the low-level SPI peripheral driver
 * implementation for the STM32F446xx microcontroller.
 *
 * Implemented functionalities:
 * 1. SPI peripheral clock control.
 * 2. SPI initialization and de-initialization.
 * 3. SPI status flag checking.
 * 4. SPI data transmission.
 * 5. SPI data reception (to be implemented).
 * 6. SPI peripheral enable/disable.
 * 7. Software and hardware NSS configuration.
 * 8. SPI interrupt configuration and handling (to be implemented).
 *
 */


/* Include SPI driver header file containing:
 * - SPI register definitions.
 * - SPI handle and configuration structures.
 * - SPI configuration macros.
 * - Peripheral clock control macros.
 */
#include "stm32f446xx_spi_driver.h"

static void spi_txe_interrupt_handle(SPI_Handle_t *pSPIandle);
static void spi_rxne_interrupt_handle(SPI_Handle_t *pSPIandle);
static void spi_ovr_err_interrupt_handle(SPI_Handle_t *pSPIandle);

/*
 * ============================================================
 * 1. SPI PERIPHERAL CLOCK CONTROL
 * ============================================================
 *
 * Function:
 * SPI_PeriClockControl()
 *
 * Purpose:
 * Enables or disables the peripheral clock of the selected
 * SPI peripheral through the RCC register.
 *
 * Parameters:
 * pSPIx  : Base address of the SPI peripheral.
 * EnorDi : ENABLE or DISABLE.
 *
 * SPI peripheral clock enable registers:
 * SPI1 and SPI4 ---> RCC_APB2ENR
 * SPI2 and SPI3 ---> RCC_APB1ENR
 *
 * Note:
 * The clock must be enabled before accessing SPI registers.
 */


void SPI_PeriClockControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi)
{
    // Check whether the SPI peripheral clock must be enabled.
    if (EnorDi == ENABLE)
    {
        // Enable SPI1 clock through RCC.
        if (pSPIx == SPI1)
        {
            SPI1_PCLK_EN();
        }

        // Enable SPI2 clock through RCC.
        else if (pSPIx == SPI2)
        {
            SPI2_PCLK_EN();
        }

        // Enable SPI3 clock through RCC.
        else if (pSPIx == SPI3)
        {
            SPI3_PCLK_EN();
        }

        // Enable SPI4 clock through RCC.
        else if (pSPIx == SPI4)
        {
            SPI4_PCLK_EN();
        }
    }

    // Check whether the SPI peripheral clock must be disabled.
    else if (EnorDi == DISABLE)
    {
        // Disable SPI1 clock.
        if (pSPIx == SPI1)
        {
            SPI1_PCLK_DIS();
        }

        // Disable SPI2 clock.
        else if (pSPIx == SPI2)
        {
            SPI2_PCLK_DIS();
        }

        // Disable SPI3 clock.
        else if (pSPIx == SPI3)
        {
            SPI3_PCLK_DIS();
        }

        // Disable SPI4 clock.
        else if (pSPIx == SPI4)
        {
            SPI4_PCLK_DIS();
        }
    }
}



/*
 * ============================================================
 * 2. SPI INITIALIZATION
 * ============================================================
 *
 * Function:
 * SPI_Init()
 *
 * Purpose:
 * Configures the SPI peripheral according to the configuration
 * parameters provided through the SPI handle structure.
 *
 * Configuration performed:
 * 1. Enables the SPI peripheral clock.
 * 2. Configures Master/Slave mode.
 * 3. Configures SPI bus mode.
 * 4. Configures SPI clock frequency.
 * 5. Configures CPOL and CPHA.
 * 6. Configures Software Slave Management.
 * 7. Configures data frame format.
 *
 * Register used:
 * SPI_CR1 (Control Register 1)
 *
 * Important:
 * The SPI peripheral should be disabled while configuring
 * its CR1 register.
 */


void SPI_Init(SPI_Handle_t *pSPIandle)
{
    // Enable the clock of the selected SPI peripheral.
    SPI_PeriClockControl(pSPIandle->pSPIx, ENABLE);


    /*
     * Temporary variable used to prepare the configuration
     * value before writing it into the SPI_CR1 register.
     *
     * Initially, all bits are cleared.
     */
    uint32_t tempreg = 0;


    // --------------------------------------------------------
    // 1. Configure SPI Device Mode (Master/Slave).
    // --------------------------------------------------------
    //
    // MSTR bit:
    // 0 = Slave mode
    // 1 = Master mode
    //
    // Shift the selected device mode to the MSTR bit position.

    tempreg |= (pSPIandle->SPIConfig.SPI_DeviceMode
                << SPI_CR1_MSTR);



    // --------------------------------------------------------
    // 2. Configure SPI Bus Configuration.
    // --------------------------------------------------------
    //
    // BIDIMODE:
    // 0 = Two-line unidirectional mode.
    // 1 = One-line bidirectional mode.
    //
    // RXONLY:
    // 1 = Receive-only mode in two-line configuration.


    if (pSPIandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_FD)
    {
        // Full Duplex:
        // Clear BIDIMODE to select two-line configuration.
        tempreg &= ~(1U << SPI_CR1_BIDIMODE);
    }

    else if (pSPIandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_HD)
    {
        // Half Duplex:
        // Set BIDIMODE to select one-line bidirectional mode.
        tempreg |= (1U << SPI_CR1_BIDIMODE);
    }

    else if (pSPIandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_SIMPLEX_RXONLY)
    {
        // Simplex Receive Only:
        // Select two-line configuration.
        tempreg &= ~(1U << SPI_CR1_BIDIMODE);

        // Enable receive-only mode.
        tempreg |= (1U << SPI_CR1_RXONLY);
    }



    // --------------------------------------------------------
    // 3. Configure SPI Clock Speed (Baud Rate).
    // --------------------------------------------------------
    //
    // BR[2:0] bits determine the SPI clock prescaler.
    //
    // SPI clock frequency = Peripheral clock / Prescaler.
    //
    // Example:
    // PCLK1 = 16 MHz and DIV8 = 2 MHz.

    tempreg |= (pSPIandle->SPIConfig.SPI_SclkSpeed
                << SPI_CR1_BR);



    // --------------------------------------------------------
    // 4. Configure Clock Polarity (CPOL).
    // --------------------------------------------------------
    //
    // CPOL = 0: SCK remains LOW when idle.
    // CPOL = 1: SCK remains HIGH when idle.

    tempreg |= (pSPIandle->SPIConfig.SPI_CPOL
                << SPI_CR1_CPOL);



    // --------------------------------------------------------
    // 5. Configure Clock Phase (CPHA).
    // --------------------------------------------------------
    //
    // CPHA = 0: First clock transition is the sampling edge.
    // CPHA = 1: Second clock transition is the sampling edge.

    tempreg |= (pSPIandle->SPIConfig.SPI_CPHA
                << SPI_CR1_CPHA);



    // --------------------------------------------------------
    // 6. Configure Software Slave Management (SSM).
    // --------------------------------------------------------
    //
    // SSM = 0: Hardware NSS management.
    // SSM = 1: Software NSS management.

    tempreg |= (pSPIandle->SPIConfig.SPI_SSM
                << SPI_CR1_SSM);



    // --------------------------------------------------------
    // 7. Configure Data Frame Format (DFF).
    // --------------------------------------------------------
    //
    // DFF = 0: 8-bit data frame.
    // DFF = 1: 16-bit data frame.

    tempreg |= (pSPIandle->SPIConfig.SPI_DFF
                << SPI_CR1_DFF);



    /*
     * Finally, write the complete configuration value
     * into SPI_CR1.
     *
     * This configures all the selected SPI operating modes
     * in a single register write.
     */
    pSPIandle->pSPIx->CR1 = tempreg;

}



/*
 * ============================================================
 * 3. SPI DE-INITIALIZATION
 * ============================================================
 *
 * Function:
 * SPI_DeInit()
 *
 * Purpose:
 * Resets all registers of the selected SPI peripheral
 * to their reset values using the RCC peripheral reset bits.
 *
 * This is useful when you want to restore the SPI peripheral
 * to its default hardware configuration.
 *
 * Note:
 * This operation does not disable the peripheral clock.
 */


void SPI_DeInit(SPI_RegDef_t *pSPIx)
{
    // Reset SPI1 peripheral registers.
    if (pSPIx == SPI1)
    {
        SPI1_REG_RESET();
    }

    // Reset SPI2 peripheral registers.
    else if (pSPIx == SPI2)
    {
        SPI2_REG_RESET();
    }

    // Reset SPI3 peripheral registers.
    else if (pSPIx == SPI3)
    {
        SPI3_REG_RESET();
    }

    // Reset SPI4 peripheral registers.
    else if (pSPIx == SPI4)
    {
        SPI4_REG_RESET();
    }

    else
    {
        // Invalid SPI peripheral: do nothing.
    }
}



/*
 * ============================================================
 * 4. SPI STATUS FLAG CHECKING
 * ============================================================
 *
 * Function:
 * SPI_GetFlagStatus()
 *
 * Purpose:
 * Checks the status of a particular SPI flag by reading
 * the SPI_SR (Status Register).
 *
 * Parameters:
 * pSPIx    : Selected SPI peripheral.
 * FlagName : Mask corresponding to the required status flag.
 *
 * Return:
 * FLAG_SET   : Requested flag is set.
 * FLAG_RESET : Requested flag is not set.
 *
 * Common SPI status flags:
 *
 * TXE  : Transmit buffer empty.
 * RXNE : Receive buffer not empty.
 * BSY  : SPI peripheral is busy.
 */


uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx, uint32_t FlagName)
{
    // Check whether the requested status flag is set.
    if (pSPIx->SR & FlagName)
    {
        return FLAG_SET;
    }

    // Return FLAG_RESET if the requested flag is cleared.
    return FLAG_RESET;
}



/*
 * ============================================================
 * 5. SPI DATA TRANSMISSION
 * ============================================================
 *
 * Function:
 * SPI_SendData()
 *
 * Purpose:
 * Transmits data through the SPI peripheral using polling.
 *
 * Parameters:
 * pSPIx     : Selected SPI peripheral.
 * pTxBuffer : Pointer to the transmit data buffer.
 * Len       : Number of data units to transmit.
 *
 * Operation:
 * 1. Wait until TXE flag becomes SET.
 * 2. Check the DFF bit to determine data frame size.
 * 3. Write 8-bit or 16-bit data into the SPI_DR register.
 * 4. Increment the buffer pointer.
 * 5. Decrement the remaining data length.
 *
 * TXE = 1 indicates that the transmit data register
 *       can accept the next data unit.
 *
 * Note:
 * In 8-bit mode, Len represents the number of bytes.
 * In 16-bit mode, Len represents the number of half-words.
 */


void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t Len)
{
    // Continue until all requested data units are transmitted.
    while (Len > 0)
    {
        /*
         * STEP 1:
         * Wait until the transmit buffer becomes empty.
         *
         * TXE = 0: Transmit buffer is not ready.
         * TXE = 1: New data can be written into SPI_DR.
         */
        while (SPI_GetFlagStatus(pSPIx, SPI_TXE_FLAG) == FLAG_RESET);


        /*
         * STEP 2:
         * Check the DFF bit in SPI_CR1.
         *
         * DFF = 1: 16-bit data frame.
         * DFF = 0: 8-bit data frame.
         */
        if (pSPIx->CR1 & (1U << SPI_CR1_DFF))
        {
            // ------------------------------------------------
            // 16-BIT DATA TRANSMISSION
            // ------------------------------------------------

            /*
             * Read 16 bits from the transmit buffer and
             * write them into the SPI data register.
             *
             * Typecasting is used to access the buffer
             * as a 16-bit pointer.
             */
            pSPIx->DR = *((uint16_t *)pTxBuffer);


            // One 16-bit data unit has been transmitted.
            Len--;


            // Move the buffer pointer forward by 2 bytes.
            pTxBuffer += 2;
        }

        else
        {
            // ------------------------------------------------
            // 8-BIT DATA TRANSMISSION
            // ------------------------------------------------

            // Write one byte into the SPI data register.
            pSPIx->DR = *pTxBuffer;


            // One 8-bit data unit has been transmitted.
            Len--;


            // Move the buffer pointer to the next byte.
            pTxBuffer++;
        }
    }
}



/*
 * ============================================================
 * 6. SPI DATA RECEPTION
 * ============================================================
 *
 * Function:
 * SPI_RecieveData()
 *
 * Purpose:
 * Reserved for implementing SPI data reception.
 *
 * Planned operation:
 * 1. Wait until RXNE flag becomes SET.
 * 2. Check the configured data frame size.
 * 3. Read 8-bit or 16-bit data from SPI_DR.
 * 4. Store received data into the receive buffer.
 * 5. Update buffer pointer and remaining length.
 *
 * NOTE:
 * This function is currently not implemented.
 */


void SPI_RecieveData(SPI_RegDef_t *pSPIx, uint8_t *pRxBuffer, uint32_t Len)
{
	 // Continue until all requested data units are transmitted.
	    while (Len > 0)
	    {
	        /*
	         * STEP 1:
	         * Wait until the transmit buffer becomes empty.
	         *
	         * TXE = 0: Transmit buffer is not ready.
	         * TXE = 1: New data can be written into SPI_DR.
	         */
	        while (SPI_GetFlagStatus(pSPIx, SPI_RXNE_FLAG) == FLAG_RESET);


	        /*
	         * STEP 2:
	         * Check the DFF bit in SPI_CR1.
	         *
	         * DFF = 1: 16-bit data frame.
	         * DFF = 0: 8-bit data frame.
	         */
	        if (pSPIx->CR1 & (1U << SPI_CR1_DFF))
	        {
	            // ------------------------------------------------
	            // 16-BIT DATA TRANSMISSION
	            // ------------------------------------------------

	            /*
	             * Read 16 bits from the transmit buffer and
	             * write them into the SPI data register.
	             *
	             * Typecasting is used to access the buffer
	             * as a 16-bit pointer.
	             */
	            *((uint16_t *)pRxBuffer)= pSPIx->DR;


	            // One 16-bit data unit has been transmitted.
	            Len--;


	            // Move the buffer pointer forward by 2 bytes.
	            pRxBuffer += 2;
	        }

	        else
	        {
	            // ------------------------------------------------
	            // 8-BIT DATA TRANSMISSION
	            // ------------------------------------------------

	            // Write one byte into the SPI data register.
	            *(pRxBuffer) = pSPIx->DR;


	            // One 8-bit data unit has been transmitted.
	            Len--;


	            // Move the buffer pointer to the next byte.
	            pRxBuffer++;
	        }
	    }

}



/*
 * ============================================================
 * 7. SPI PERIPHERAL ENABLE / DISABLE
 * ============================================================
 *
 * Function:
 * SPI_PeripheralControl()
 *
 * Purpose:
 * Enables or disables the SPI peripheral using the SPE bit
 * in SPI_CR1.
 *
 * SPE:
 * 0 = SPI peripheral disabled.
 * 1 = SPI peripheral enabled.
 *
 * Important:
 * SPI must be enabled before starting communication.
 */


void SPI_PeripheralControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi)
{
    if (EnorDi == ENABLE)
    {
        // Set SPE bit to enable the SPI peripheral.
        pSPIx->CR1 |= (1U << SPI_CR1_SPE);
    }

    else if (EnorDi == DISABLE)
    {
        // Clear SPE bit to disable the SPI peripheral.
        pSPIx->CR1 &= ~(1U << SPI_CR1_SPE);
    }
}



/*
 * ============================================================
 * 8. SOFTWARE SLAVE SELECT INTERNAL CONFIGURATION
 * ============================================================
 *
 * Function:
 * SPI_SSIConfig()
 *
 * Purpose:
 * Sets or clears the SSI bit in SPI_CR1.
 *
 * SSI:
 * Internal Slave Select register bit.
 *
 * When SSM = 1:
 * SSI determines the internal NSS signal level.
 *
 * In Master mode, SSI must normally be HIGH to prevent
 * a Mode Fault condition when using software NSS management.
 *
 * Note:
 * SSI does not directly control an external NSS GPIO pin.
 */


void SPI_SSIConfig(SPI_RegDef_t *pSPIx, uint8_t EnorDi)
{
    if (EnorDi == ENABLE)
    {
        // Set SSI bit to HIGH.
        pSPIx->CR1 |= (1U << SPI_CR1_SSI);
    }

    else if (EnorDi == DISABLE)
    {
        // Clear SSI bit to LOW.
        pSPIx->CR1 &= ~(1U << SPI_CR1_SSI);
    }
}



/*
 * ============================================================
 * 9. HARDWARE SLAVE SELECT OUTPUT CONFIGURATION
 * ============================================================
 *
 * Function:
 * SPI_SSOEConfig()
 *
 * Purpose:
 * Enables or disables the hardware NSS output using
 * the SSOE bit in SPI_CR2.
 *
 * SSOE:
 * 0 = Hardware NSS output disabled.
 * 1 = Hardware NSS output enabled.
 *
 * Used when:
 * SPI operates in Master mode with hardware NSS management.
 *
 * Note:
 * The corresponding NSS GPIO pin must also be configured
 * in Alternate Function mode.
 */


void SPI_SSOEConfig(SPI_RegDef_t *pSPIx, uint8_t EnorDi)
{
    if (EnorDi == ENABLE)
    {
        // Enable hardware NSS output.
        pSPIx->CR2 |= (1U << SPI_CR2_SSOE);
    }

    else if (EnorDi == DISABLE)
    {
        // Disable hardware NSS output.
        pSPIx->CR2 &= ~(1U << SPI_CR2_SSOE);
    }
}



/*
 * ============================================================
 * 10. SPI INTERRUPT CONFIGURATION
 * ============================================================
 *
 * Function:
 * SPI_IRQITConfig()
 *
 * Purpose:
 * Enables or disables the selected SPI interrupt
 * in the NVIC.
 *
 * Parameters:
 * IRQNumber : NVIC interrupt number.
 * EnorDi    : ENABLE or DISABLE.
 *
 * NOTE:
 * Currently not implemented.
 */


void SPI_IRQITConfig(uint8_t IRQNumber, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
		{
	       if(IRQNumber <= 31)
	       {
	    	   // Program ISER0 register
	    	   *NVIC_ISER0 |= (1 << IRQNumber);

	       }
	       else if (IRQNumber > 31 && IRQNumber < 64)
	       {
	    	   // Program ISER1 register
	    	   *NVIC_ISER1 |= (1 << (IRQNumber % 32));
	       }
	       else if (IRQNumber > 64 && IRQNumber < 96)
	       {
	    	   // Program ISER2 register
	    	   *NVIC_ISER2 |= (1 << (IRQNumber % 64));
	       }

		}
		else
		{
			   if(IRQNumber <= 31)
			       {
			    	   // Program ICER0 register
				       *NVIC_ICER0 |= (1 << IRQNumber);

			       }
			       else if (IRQNumber > 31 && IRQNumber < 64)
			       {
			    	   // Program ICER1 register
			    	   *NVIC_ICER1 |= (1 << (IRQNumber % 32));
			       }
			       else if (IRQNumber > 64 && IRQNumber < 96)
			       {
			    	   // Program ICER2 register
			    	   *NVIC_ICER2 |= (1 << (IRQNumber % 64));
			       }

		}

}



/*
 * ============================================================
 * 11. SPI INTERRUPT PRIORITY CONFIGURATION
 * ============================================================
 *
 * Function:
 * SPI_IRQPriorityConfig()
 *
 * Purpose:
 * Configures the priority of the selected SPI interrupt
 * in the NVIC.
 *
 * Parameters:
 * IRQNumber   : NVIC interrupt number.
 * IRQPriority : Priority assigned to the interrupt.
 *
 * NOTE:
 * Currently not implemented.
 */


void SPI_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority)
{

	  //1. first find out the IPR register
		uint8_t iprx = IRQNumber/4;
		uint8_t iprx_section = IRQNumber%4;

		uint8_t shift_amount = (8*iprx_section) + (8 - NO_PR_BITS_IMPLEMENTED);
		*(NVIC_PR_BASE_ADDR + (iprx)) |= (IRQPriority << shift_amount);

}



/*
 * ============================================================
 * 12. SPI INTERRUPT SERVICE ROUTINE HANDLING
 * ============================================================
 *
 * Function:
 * SPI_IRQHandling()
 *
 * Purpose:
 * Handles SPI interrupt events such as:
 *
 * 1. Transmit buffer empty (TXE).
 * 2. Receive buffer not empty (RXNE).
 * 3. Overrun error (OVR).
 * 4. Other SPI interrupt conditions.
 *
 * The SPI handle contains the information required
 * to identify the active SPI communication.
 *
 * NOTE:
 * Currently not implemented.
 */


void SPI_IRQHandling(SPI_Handle_t *pHandle)
{
   uint8_t temp1 , temp2;
   //first lets check for the TXE
   temp1 = pHandle->pSPIx->SR & (1 << SPI_SR_TXE);
   temp2 = pHandle->pSPIx->CR2 & (1 << SPI_CR2_TXEIE);

   if(temp1 && temp2)
   {
	   //handle TXE
	   spi_txe_interrupt_handle(pHandle);
   }

   //first lets check for the RXNE
   temp1 = pHandle->pSPIx->SR & (1 << SPI_SR_RXNE);
   temp2 = pHandle->pSPIx->CR2 & (1 << SPI_CR2_RXNEIE);

   if(temp1 && temp2)
   {
  	   //handle RXNE
  	   spi_rxne_interrupt_handle(pHandle);
   }

   //first lets check for the OVR
   temp1 = pHandle->pSPIx->SR & (1 << SPI_SR_OVR);
   temp2 = pHandle->pSPIx->CR2 & (1 << SPI_CR2_ERRIE);

   if(temp1 && temp2)
   {
  	   //handle ovr error
  	   spi_ovr_err_interrupt_handle(pHandle);
   }
}



uint8_t SPI_SendData_IT(SPI_Handle_t *pSPIHandle , uint8_t *pTxBuffer , uint32_t Len)
{
	uint8_t state = pSPIHandle->TxState;
	if(state != SPI_BUST_IN_TX )
	{
	//1. Save the Tx buffer address and Len information in some global variables
	pSPIHandle->pTxBUffer = pTxBuffer;
	pSPIHandle->TxLen = Len;

	//2. Mark the SPI state as busy in transmission so that
	// no other code can take over same SPI peripheral until transmission is over
	pSPIHandle->TxState = SPI_BUST_IN_TX;

	//3. Enable the TXEIE control bit to get interrupt whenever TXE flag is set is SR
	pSPIHandle->pSPIx->CR2 |= (1 << SPI_CR2_TXEIE);
	}
	//4. Data Transmission will be handled by the ISR Code

	return state;
}

uint8_t SPI_RecieveData_IT(SPI_Handle_t *pSPIHandle , uint8_t *pRxBuffer , uint32_t Len)
{

	uint8_t state = pSPIHandle->RxState;
	if(state != SPI_BUST_IN_RX )
	{
	//1. Save the Tx buffer address and Len information in some global variables
	pSPIHandle->pRxBUffer = pRxBuffer;
	pSPIHandle->RxLen = Len;

	//2. Mark the SPI state as busy in transmission so that
	// no other code can take over same SPI peripheral until transmission is over
	pSPIHandle->RxState = SPI_BUST_IN_RX;

	//3. Enable the TXEIE control bit to get interrupt whenever TXE flag is set is SR
	pSPIHandle->pSPIx->CR2 |= (1 << SPI_CR2_RXNEIE);
	}
	//4. Data Transmission will be handled by the ISR Code

	return state;
}

//some helper function
static void spi_txe_interrupt_handle(SPI_Handle_t *pSPIandle)
     {
	      /*
	         * STEP 2:
	         * Check the DFF bit in SPI_CR1.
	         *
	         * DFF = 1: 16-bit data frame.
	         * DFF = 0: 8-bit data frame.
	         */
	        if (pSPIandle->pSPIx->CR1 & (1U << SPI_CR1_DFF))
	        {
	            // ------------------------------------------------
	            // 16-BIT DATA TRANSMISSION
	            // ------------------------------------------------

	            /*
	             * Read 16 bits from the transmit buffer and
	             * write them into the SPI data register.
	             *
	             * Typecasting is used to access the buffer
	             * as a 16-bit pointer.
	             */
	        	pSPIandle->pSPIx->DR = *((uint16_t *)pSPIandle->pTxBUffer);


	            // One 16-bit data unit has been transmitted.
	        	pSPIandle->TxLen--;
	        	pSPIandle->TxLen--;


	            // Move the buffer pointer forward by 2 bytes.
	        	pSPIandle->pTxBUffer += 2;
	        }

	        else
	        {
	            // ------------------------------------------------
	            // 8-BIT DATA TRANSMISSION
	            // ------------------------------------------------

	            // Write one byte into the SPI data register.
	        	pSPIandle->pSPIx->DR = *pSPIandle->pTxBUffer;


	            // One 8-bit data unit has been transmitted.
	        	pSPIandle->TxLen--;


	            // Move the buffer pointer to the next byte.
	            pSPIandle->pTxBUffer++;
	        }
	        if(!pSPIandle->TxLen)
	        {
               //TxLen is zero so, close the SPI transmission and inform the application that
	           //tx is over
	           //this prevents interrupts from setting uo of txe flag
	        	SPI_Close_Transmission(pSPIandle);
	        	SPI_ApplicationEventCallback(pSPIandle , SPI_EVENT_TX_CMPLT);
	        }


}
static void spi_rxne_interrupt_handle(SPI_Handle_t *pSPIandle)
{
    /*
       * STEP 2:
       * Check the DFF bit in SPI_CR1.
       *
       * DFF = 1: 16-bit data frame.
       * DFF = 0: 8-bit data frame.
       */
      if (pSPIandle->pSPIx->CR1 & (1U << SPI_CR1_DFF))
      {
          // ------------------------------------------------
          // 16-BIT DATA TRANSMISSION
          // ------------------------------------------------

          /*
           * Read 16 bits from the transmit buffer and
           * write them into the SPI data register.
           *
           * Typecasting is used to access the buffer
           * as a 16-bit pointer.
           */
    	 *((uint16_t *)pSPIandle->pRxBUffer) = pSPIandle->pSPIx->DR;

         // Move the buffer pointer forward by 2 bytes.
     	  pSPIandle->pRxBUffer -= 2;

          // One 16-bit data unit has been transmitted.
      	  pSPIandle->pRxBUffer--;
      	  pSPIandle->pRxBUffer--;

      }

      else
      {
          // ------------------------------------------------
          // 8-BIT DATA TRANSMISSION
          // ------------------------------------------------

          // Write one byte into the SPI data register.
    	  *pSPIandle->pRxBUffer = pSPIandle->pSPIx->DR;


          // One 8-bit data unit has been transmitted.
      	  pSPIandle->RxLen--;


          // Move the buffer pointer to the next byte.
          pSPIandle->pRxBUffer--;
      }
      if(!pSPIandle->RxLen)
      {
         //TxLen is zero so, close the SPI transmission and inform the application that
         //tx is over
         //this prevents interrupts from setting uo of txe flag
    	SPI_Close_Reception(pSPIandle);
      	SPI_ApplicationEventCallback(pSPIandle , SPI_EVENT_RX_CMPLT);
      }
}


static void spi_ovr_err_interrupt_handle(SPI_Handle_t *pSPIandle)
{
   uint8_t temp;
   //1. clear the OVR flag
   if(pSPIandle->TxState != SPI_BUST_IN_TX)
   {
       temp = pSPIandle->pSPIx->DR;
       temp = pSPIandle->pSPIx->SR;
   }
   (void)temp;
   //2. inform the application
   SPI_ApplicationEventCallback(pSPIandle , SPI_EVENT_OVR_ERR);
}

void SPI_ClearOVRFlag(SPI_RegDef_t *pSPIx)
{
	 uint8_t temp;
	 temp = pSPIx->DR;
	 temp = pSPIx->SR;
	 (void)temp;
}
void SPI_Close_Transmission(SPI_Handle_t *pHandle)
{
	//TxLen is zero so, close the SPI transmission and inform the application that
		           //tx is over
		           //this prevents interrupts from setting uo of txe flag
		        	pHandle->pSPIx->CR2 &= ~(1 << SPI_CR2_TXEIE );
		        	pHandle->pTxBUffer = NULL;
		        	pHandle->TxLen = 0;
		        	pHandle->TxState = SPI_READY;
}
void SPI_Close_Reception(SPI_Handle_t *pHandle)
{
	//TxLen is zero so, close the SPI transmission and inform the application that
	         //tx is over
	         //this prevents interrupts from setting uo of txe flag
	      	pHandle->pSPIx->CR2 &= ~(1 << SPI_CR2_RXNEIE );
	      	pHandle->pRxBUffer = NULL;
	      	pHandle->RxLen = 0;
	      	pHandle->RxState = SPI_READY;
}

