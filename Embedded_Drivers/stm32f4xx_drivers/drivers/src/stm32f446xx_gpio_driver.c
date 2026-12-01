#include "stm32f446xx_gpio_driver.h"

/**
 * @brief  Enables or disables the peripheral clock for the given GPIO port.
 *
 * @param  pGPIOx  Pointer to the GPIO peripheral register structure.
 * @param  EnorDi  Clock control command: ENABLE or DISABLE.
 *
 * @retval None
 *
 * @note   The GPIO peripheral clock must be enabled before accessing
 *         the GPIO registers.
 */
void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx, uint8_t EnorDi)
{
    if (EnorDi == ENABLE)
    {
        if (pGPIOx == GPIOA)
        {
            GPIOA_PCLK_EN();
        }
        else if (pGPIOx == GPIOB)
        {
            GPIOB_PCLK_EN();
        }
        else if (pGPIOx == GPIOC)
        {
            GPIOC_PCLK_EN();
        }
        else if (pGPIOx == GPIOD)
        {
            GPIOD_PCLK_EN();
        }
        else if (pGPIOx == GPIOE)
        {
            GPIOE_PCLK_EN();
        }
        else if (pGPIOx == GPIOF)
        {
            GPIOF_PCLK_EN();
        }
        else if (pGPIOx == GPIOG)
        {
            GPIOG_PCLK_EN();
        }
        else if (pGPIOx == GPIOH)
        {
            GPIOH_PCLK_EN();
        }
    }
    else if (EnorDi == DISABLE)
    {
        if (pGPIOx == GPIOA)
        {
            GPIOA_PCLK_DIS();
        }
        else if (pGPIOx == GPIOB)
        {
            GPIOB_PCLK_DIS();
        }
        else if (pGPIOx == GPIOC)
        {
            GPIOC_PCLK_DIS();
        }
        else if (pGPIOx == GPIOD)
        {
            GPIOD_PCLK_DIS();
        }
        else if (pGPIOx == GPIOE)
        {
            GPIOE_PCLK_DIS();
        }
        else if (pGPIOx == GPIOF)
        {
            GPIOF_PCLK_DIS();
        }
        else if (pGPIOx == GPIOG)
        {
            GPIOG_PCLK_DIS();
        }
        else if (pGPIOx == GPIOH)
        {
            GPIOH_PCLK_DIS();
        }
    }
}


/**
 * @brief  Initializes the GPIO pin according to the specified configuration.
 *
 * @param  pGPIOHandle  Pointer to the GPIO handle containing the GPIO port,
 *                      pin number, mode, speed, pull-up/pull-down settings,
 *                      output type, and alternate function configuration.
 *
 * @retval None
 *
 * @note   The peripheral clock should be enabled before GPIO initialization.
 */
void GPIO_Init(GPIO_Handle_t *pGPIOHandle)
{
	uint32_t temp = 0;
	uint8_t temp1 = 0;
	uint8_t temp2 = 0;

	//enable the peripheral clock
	GPIO_PeriClockControl(pGPIOHandle->pGPIOx , ENABLE);

	// 1 . configure the mode of GPIO pin
	if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode <= GPIO_MODE_ANALOG)
	{
		temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinMode << (2*pGPIOHandle->GPIO_PinConfig.GPIO_PinNUMber));
		pGPIOHandle->pGPIOx->MODER &= ~(0x3 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNUMber);
		pGPIOHandle->pGPIOx->MODER |= temp;

	}else
	{
		if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_FT)
		 {
			//1 configure the FTSR
			EXTI->FTSR |= (1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNUMber) ;
			//2. clear the corresponding RTSR bit
			EXTI->RTSR &= ~(1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNUMber) ;

		 }
		else if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_RT)
		{
			//1 configure the FTSR
			EXTI->RTSR |= (1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNUMber) ;
			//2. clear the corresponding RTSR bit
			EXTI->FTSR &= ~(1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNUMber) ;

		}
		else if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_RFT)
		{
			//1 configure the both
			EXTI->FTSR |= (1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNUMber) ;
			EXTI->RTSR |= (1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNUMber) ;
		}

		//2. configure the GPIO port selection in SYSCFG_EXTICR
		temp1 |= (pGPIOHandle->GPIO_PinConfig.GPIO_PinNUMber/4);
		temp2 |= (pGPIOHandle->GPIO_PinConfig.GPIO_PinNUMber%4);
		uint8_t portcode = GPIO_BASEADDR_TO_CODE(pGPIOHandle->pGPIOx);
		SYSCFG_PCLK_EN();
		SYSCFG->EXTICR[temp1] =(portcode << (4*temp2));

		//3. enable the EXTI interrupt delivery using IMR
		EXTI->IMR |= (1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNUMber);

	}
// 2 . configure the speed of pin
	temp = 0;
	temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinSpeed << (2*pGPIOHandle->GPIO_PinConfig.GPIO_PinNUMber));
	pGPIOHandle->pGPIOx->OSPEEDR &= ~(0x3 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNUMber);
	pGPIOHandle->pGPIOx->OSPEEDR |= temp;

// 3 . configure the pupd settings
	temp = 0;
	temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinPuPdControl << (2*pGPIOHandle->GPIO_PinConfig.GPIO_PinNUMber));
	pGPIOHandle->pGPIOx->PUPDR &= ~(0x3 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNUMber);
	pGPIOHandle->pGPIOx->PUPDR |= temp;

// 4 . configure the output type settings
		temp = 0;
		temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinOPType << (1*pGPIOHandle->GPIO_PinConfig.GPIO_PinNUMber));
		pGPIOHandle->pGPIOx->OTYPER &= ~(0x1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNUMber);
		pGPIOHandle->pGPIOx->OTYPER |= temp;

// 5 . configure the alt functionality settings
       if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_ALTFN )
       {
         //configure the alt function register
    	   uint32_t temp1 , temp2;
    	   temp1 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNUMber/8;
    	   temp2 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNUMber%8;
    	   pGPIOHandle->pGPIOx->AFR[temp1] &= ~(0xF << (4*temp2));
    	   pGPIOHandle->pGPIOx->AFR[temp1] |= (pGPIOHandle->GPIO_PinConfig.GPIO_PinAltFunMode << (4*temp2));

       }
}


/**
 * @brief  Resets the specified GPIO peripheral registers to their default
 *         reset values.
 *
 * @param  pGPIOx  Pointer to the GPIO peripheral register structure.
 *
 * @retval None
 *
 * @note   This function typically uses the RCC peripheral reset registers
 *         to reset the selected GPIO port.
 */
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx)
{
	if (pGPIOx == GPIOA)
	{
	    GPIOA_REG_RESET();
	}
	else if (pGPIOx == GPIOB)
	{
	    GPIOB_REG_RESET();
	}
	else if (pGPIOx == GPIOC)
	{
	    GPIOC_REG_RESET();
	}
	else if (pGPIOx == GPIOD)
	{
	    GPIOD_REG_RESET();
	}
	else if (pGPIOx == GPIOE)
	{
	    GPIOE_REG_RESET();
	}
	else if (pGPIOx == GPIOF)
	{
	    GPIOF_REG_RESET();
	}
	else if (pGPIOx == GPIOG)
	{
	    GPIOG_REG_RESET();
	}
	else if (pGPIOx == GPIOH)
	{
	    GPIOH_REG_RESET();
	}
	else
	{
		//pass
	}
}


/**
 * @brief  Reads the logic level of a specific GPIO input pin.
 *
 * @param  pGPIOx     Pointer to the GPIO peripheral register structure.
 * @param  PinNumber  GPIO pin number to read (0 to 15).
 *
 * @retval uint8_t    Logic level of the specified pin (0 or 1).
 */
uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber)
{
	uint8_t value;
	value = (uint8_t)(pGPIOx->IDR >>PinNumber)& 0X00000001;
	return value;
}


/**
 * @brief  Reads the input logic levels of all pins of a GPIO port.
 *
 * @param  pGPIOx  Pointer to the GPIO peripheral register structure.
 *
 * @retval uint16_t  The 16-bit value representing the input states of
 *                   GPIO pins 0 through 15.
 */
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx)
{
	uint16_t value;
	value = (uint16_t)(pGPIOx->IDR);
	return value;
}


/**
 * @brief  Sets or resets the output level of a specific GPIO pin.
 *
 * @param  pGPIOx     Pointer to the GPIO peripheral register structure.
 * @param  PinNumber  GPIO pin number to write (0 to 15).
 * @param  Value      Desired output logic level (0 or 1).
 *
 * @retval None
 *
 * @note   The GPIO pin must be configured in an appropriate output mode
 *         for the operation to control the physical output level.
 */
void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx,
                           uint8_t PinNumber,
                           uint8_t Value)
{
	if(Value == GPIO_PIN_SET)
	{
      // write 1 to the output data register at the bit filed corresponding to the pin number
		pGPIOx->ODR |=(1 << PinNumber);
	}
	else
	{
		//write 0
		pGPIOx->ODR &= ~(1 << PinNumber);
	}
}


/**
 * @brief  Writes a 16-bit value to the output data register of a GPIO port.
 *
 * @param  pGPIOx  Pointer to the GPIO peripheral register structure.
 * @param  Value   16-bit value to write to the GPIO output pins.
 *
 * @retval None
 *
 * @note   Each bit of Value corresponds to one GPIO pin, from pin 0 to pin 15.
 *         Writing this register updates the output data register (ODR).
 */
void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx, uint16_t Value)
{
      // write 1 to the output data register
		pGPIOx->ODR = Value ;
}


/**
 * @brief  Toggles the output logic level of a specific GPIO pin.
 *
 * @param  pGPIOx     Pointer to the GPIO peripheral register structure.
 * @param  PinNumber  GPIO pin number to toggle (0 to 15).
 *
 * @retval None
 *
 * @note   If the pin output is LOW, it becomes HIGH; if it is HIGH,
 *         it becomes LOW. This is commonly used for LED blinking.
 */
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber)
{
	pGPIOx->ODR ^= (1 << PinNumber );
}


/**
 * @brief  Configures the NVIC interrupt for a specified IRQ number.
 *
 * @param  IRQNumber    Interrupt request number to configure.
 * @param  IRQPriority  Priority level to assign to the interrupt.
 * @param  EnorDi       Interrupt control command: ENABLE or DISABLE.
 *
 * @retval None
 *
 * @note   This function configures the Nested Vectored Interrupt Controller
 *         (NVIC). It does not configure the GPIO pin's EXTI trigger or
 *         routing; those settings must be configured separately.
 */
void GPIO_IRQITConfig(uint8_t IRQNumber,
                    uint8_t EnorDi)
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

void GPIO_IRQPriorityConfig(uint8_t IRQNumber , uint32_t IRQPriority)
{
   //1. first find out the IPR register
	uint8_t iprx = IRQNumber/4;
	uint8_t iprx_section = IRQNumber%4;

	uint8_t shift_amount = (8*iprx_section) + (8 - NO_PR_BITS_IMPLEMENTED);
	*(NVIC_PR_BASE_ADDR + (iprx)) |= (IRQPriority << shift_amount);

}


/**
 * @brief  Handles a pending GPIO external interrupt for the specified pin.
 *
 * @param  PinNumber  GPIO pin number whose pending EXTI interrupt flag
 *                    must be cleared (typically 0 to 15).
 *
 * @retval None
 *
 * @note   This function typically clears the corresponding pending bit
 *         in the EXTI pending register. It is generally called from the
 *         appropriate EXTI interrupt service routine (ISR).
 */
void GPIO_IRQHandling(uint8_t PinNumber)
{
	//clear the EXTI PR register corresponding to the pin number
	if(EXTI->PR & (1 << PinNumber))
	{
        //clear
		EXTI->PR |= (1 << PinNumber);
	}
}


