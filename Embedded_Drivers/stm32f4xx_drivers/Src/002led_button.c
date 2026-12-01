/*
 * 002led_button.c
 *
 *  Created on: Oct 18, 2026
 *      Author: Nandkishor
 */


/*
 * 001ledtoggle.c
 *
 *  Created on: Oct 18, 2026
 *      Author: Nandkishor
 */

#include "stm32f446xx.h"
#include "stm32f446xx_gpio_driver.h"

void delay (void)
{
	for(uint32_t i = 0; i<500000/2 ; i++);
}
int main(void)
{
	uint8_t value = 0 ;
	GPIO_Handle_t GpioLed , GpioBtn;
	GpioLed.pGPIOx = GPIOA;
	GpioLed.GPIO_PinConfig.GPIO_PinNUMber = GPIO_PIN_NO_5;
	GpioLed.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	GpioLed.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	GpioLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	GpioLed.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	GPIO_PeriClockControl(GPIOA , ENABLE);
	GPIO_Init(&GpioLed);

	GpioBtn.pGPIOx = GPIOC;
	GpioBtn.GPIO_PinConfig.GPIO_PinNUMber = GPIO_PIN_NO_13;
	GpioBtn.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
	GpioBtn.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	GpioBtn.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	GPIO_PeriClockControl(GPIOC , ENABLE);
	GPIO_Init(&GpioBtn);

	while(1)
	{
		value = GPIO_ReadFromInputPin(GPIOC , GPIO_PIN_NO_13);
		if (value ==  RESET)
		{
			delay ();
			GPIO_ToggleOutputPin(GPIOA,GPIO_PIN_NO_5);
//			 GPIO_WriteToOutputPin(GPIOA,GPIO_PIN_NO_5,RESET);
		}
		else
		{
//			 GPIO_WriteToOutputPin(GPIOA,GPIO_PIN_NO_5,SET);
		}

	}

	return 0;
}
