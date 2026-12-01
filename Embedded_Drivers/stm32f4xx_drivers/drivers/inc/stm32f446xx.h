/*
 * stm32f446xx.h
 *
 *  Created on: Oct 10, 2026
 *      Author: Nandkishor
 */

#ifndef INC_STM32F446XX_H_
#define INC_STM32F446XX_H_

#include <stdint.h>
#include <stddef.h>
#include <string.h>

#define __weak   __attribute__((weak))

/*********START : processor Specific Details *************/
#define NVIC_ISER0 			((volatile uint32_t*)0xE000E100)
#define NVIC_ISER1 			((volatile uint32_t*)0xE000E104)
#define NVIC_ISER2 			((volatile uint32_t*)0xE000E108)
#define NVIC_ISER3 			(((volatile uint32_t*)0xE000E10C)

#define NVIC_ICER0 			((volatile uint32_t*)0XE000E180)
#define NVIC_ICER1 			((volatile uint32_t*)0XE000E184)
#define NVIC_ICER2 			((volatile uint32_t*)0XE000E188)
#define NVIC_ICER3 			((volatile uint32_t*)0XE000E18C)

/*
 * ARM CORTEX MX Processor Priority Register Address Calculation
 * */
#define NVIC_PR_BASE_ADDR   ((volatile uint32_t*)0xE000E400)

/*
 * ARM CORTEX MX Processor number of priority bits implemented in Priority Register
 * */
#define NO_PR_BITS_IMPLEMENTED   4

/*********END : processor Specific Details *************/
/*
 * Base address of flash and SRAM memories
 * */

#define FLASH_BASEADDR 		0x08000000U
#define SRAM1_BASEADDR		0x20000000U
#define SRAM2_BASEADDR		0x2001C000U
#define ROM_BASEADDR        0x1FFF0000U  /*system_memory*/
#define SRAM 				SRAM1_BASEADDR

/*
 * AHBx and APBx Bus Peripheral base addresses
 * */

#define PERIPHERAL_BASEADDR 0x40000000U
#define APB1PERIPH_BASEADDR PERIPHERAL_BASEADDR
#define APB2PERIPH_BASEADDR 0x40010000U
#define AHB1PERIPH_BASEADDR 0x40020000U
#define AHB2PERIPH_BASEADDR 0x50000000U

/*
 * Base addresses of peripherals which are hanging on AHB1 bus
 */
#define GPIOA_BASEADDR (AHB1PERIPH_BASEADDR + 0x0000U)
#define GPIOB_BASEADDR (AHB1PERIPH_BASEADDR + 0x0400U)
#define GPIOC_BASEADDR (AHB1PERIPH_BASEADDR + 0x0800U)
#define GPIOD_BASEADDR (AHB1PERIPH_BASEADDR + 0x0C00U)
#define GPIOE_BASEADDR (AHB1PERIPH_BASEADDR + 0x1000U)
#define GPIOF_BASEADDR (AHB1PERIPH_BASEADDR + 0x1400U)
#define GPIOG_BASEADDR (AHB1PERIPH_BASEADDR + 0x1800U)
#define GPIOH_BASEADDR (AHB1PERIPH_BASEADDR + 0x1C00U)

#define RCC_BASEADDR   (AHB1PERIPH_BASEADDR + 0x3800U)

/*
 * Base addresses of peripherals which are hanging on APB1 bus
 */
#define I2C1_BASEADDR    (APB1PERIPH_BASEADDR +  0x5400U)
#define I2C2_BASEADDR    (APB1PERIPH_BASEADDR +  0x5800U)
#define I2C3_BASEADDR    (APB1PERIPH_BASEADDR +  0x5C00U)

#define SPI2_BASEADDR    (APB1PERIPH_BASEADDR +  0x3800U)
#define SPI3_BASEADDR  	 (APB1PERIPH_BASEADDR +  0x3C00U)

#define UART4_BASEADDR   (APB1PERIPH_BASEADDR + 0x4C00U)
#define UART5_BASEADDR   (APB1PERIPH_BASEADDR + 0x5000U)
#define USART2_BASEADDR  (APB1PERIPH_BASEADDR + 0x4400U)
#define USART3_BASEADDR  (APB1PERIPH_BASEADDR + 0x4800U)

/*
 * Base addresses of peripherals which are hanging on APB2 bus
 */
 #define SPI1_BASEADDR   (APB2PERIPH_BASEADDR + 0x3000U)
 #define SPI4_BASEADDR   (APB2PERIPH_BASEADDR + 0x3400U)

 #define USART1_BASEADDR (APB2PERIPH_BASEADDR + 0x1000U)
 #define USART6_BASEADDR (APB2PERIPH_BASEADDR + 0x1400U)

 #define SYSCFG_BASEADDR (APB2PERIPH_BASEADDR + 0x3800U)
 #define EXTI_BASEADDR   (APB2PERIPH_BASEADDR + 0x3C00U)



/*
 * Peripheral register definition structure for GPIO
 * STM32F446RE
 */

typedef struct
{
    volatile uint32_t MODER;    /* Offset: 0x00 */
    volatile uint32_t OTYPER;   /* Offset: 0x04 */
    volatile uint32_t OSPEEDR;  /* Offset: 0x08 */
    volatile uint32_t PUPDR;    /* Offset: 0x0C */
    volatile uint32_t IDR;      /* Offset: 0x10 */
    volatile uint32_t ODR;      /* Offset: 0x14 */
    volatile uint32_t BSRR;     /* Offset: 0x18 */
    volatile uint32_t LCKR;     /* Offset: 0x1C */
    volatile uint32_t AFR[2];   /* Offset: 0x20, 0x24 */

} GPIO_RegDef_t;

/*
 * peripheral register definition structure for RCC
 * */

typedef struct
{
    volatile uint32_t CR;           // 0x00
    volatile uint32_t PLLCFGR;      // 0x04
    volatile uint32_t CFGR;         // 0x08
    volatile uint32_t CIR;          // 0x0C

    volatile uint32_t AHB1RSTR;     // 0x10
    volatile uint32_t AHB2RSTR;     // 0x14
    volatile uint32_t AHB3RSTR;     // 0x18
    uint32_t RESERVED0;             // 0x1C

    volatile uint32_t APB1RSTR;     // 0x20
    volatile uint32_t APB2RSTR;     // 0x24
    uint32_t RESERVED1[2];          // 0x28, 0x2C

    volatile uint32_t AHB1ENR;      // 0x30
    volatile uint32_t AHB2ENR;      // 0x34
    volatile uint32_t AHB3ENR;      // 0x38
    uint32_t RESERVED2;             // 0x3C

    volatile uint32_t APB1ENR;      // 0x40
    volatile uint32_t APB2ENR;      // 0x44
    uint32_t RESERVED3[2];          // 0x48, 0x4C

    volatile uint32_t AHB1LPENR;    // 0x50
    volatile uint32_t AHB2LPENR;    // 0x54
    volatile uint32_t AHB3LPENR;    // 0x58
    uint32_t RESERVED4;             // 0x5C

    volatile uint32_t APB1LPENR;    // 0x60
    volatile uint32_t APB2LPENR;    // 0x64
    uint32_t RESERVED5[2];          // 0x68, 0x6C

    volatile uint32_t BDCR;         // 0x70
    volatile uint32_t CSR;          // 0x74
    uint32_t RESERVED6[2];          // 0x78, 0x7C

    volatile uint32_t SSCGR;        // 0x80
    volatile uint32_t PLLI2SCFGR;   // 0x84
    volatile uint32_t PLLSAICFGR;   // 0x88
    volatile uint32_t DCKCFGR;      // 0x8C
    volatile uint32_t CKGATENR;     // 0x90
    volatile uint32_t DCKCFGR2;     // 0x94

} RCC_RegDef_t;

/*
 * peripheral register definition structure for EXTI
 * */
typedef struct
{
    volatile uint32_t IMR;      /* Interrupt Mask Register       Offset: 0x00 */
    volatile uint32_t EMR;      /* Event Mask Register           Offset: 0x04 */
    volatile uint32_t RTSR;     /* Rising Trigger Selection      Offset: 0x08 */
    volatile uint32_t FTSR;     /* Falling Trigger Selection     Offset: 0x0C */
    volatile uint32_t SWIER;    /* Software Interrupt Event      Offset: 0x10 */
    volatile uint32_t PR;       /* Pending Register              Offset: 0x14 */

} EXTI_RegDef_t;


/*
 * SYSCFG Peripheral Register Definition Structure
 * Base address: 0x40013800
 */

typedef struct
{
    volatile uint32_t MEMRMP;      /* Offset: 0x00 */
    volatile uint32_t PMC;         /* Offset: 0x04 */
    volatile uint32_t EXTICR[4];   /* Offset: 0x08, 0x0C, 0x10, 0x14 */

    uint32_t RESERVED1[2];         /* Reserved: 0x18, 0x1C */

    volatile uint32_t CMPCR;       /* Offset: 0x20 */

    uint32_t RESERVED2[2];         /* Reserved: 0x24, 0x28 */

    volatile uint32_t CFGR;        /* Offset: 0x2C */

} SYSCFG_RegDef_t;


typedef struct
{
    volatile uint32_t CR1;       // SPI Control Register 1
    volatile uint32_t CR2;       // SPI Control Register 2
    volatile uint32_t SR;        // SPI Status Register
    volatile uint32_t DR;        // SPI Data Register
    volatile uint32_t CRCPR;     // SPI CRC Polynomial Register
    volatile uint32_t RXCRCR;    // SPI RX CRC Register
    volatile uint32_t TXCRCR;    // SPI TX CRC Register
    volatile uint32_t I2SCFGR;   // I2S Configuration Register
    volatile uint32_t I2SPR;     // I2S Prescaler Register

} SPI_RegDef_t;

/*
 * peripheral definitions (peripherals base addresses type-casetd to xxx_RegDef_t)
 */

#define GPIOA ((GPIO_RegDef_t*)GPIOA_BASEADDR)
#define GPIOB ((GPIO_RegDef_t*)GPIOB_BASEADDR)
#define GPIOC ((GPIO_RegDef_t*)GPIOC_BASEADDR)
#define GPIOD ((GPIO_RegDef_t*)GPIOD_BASEADDR)
#define GPIOE ((GPIO_RegDef_t*)GPIOE_BASEADDR)
#define GPIOF ((GPIO_RegDef_t*)GPIOF_BASEADDR)
#define GPIOG ((GPIO_RegDef_t*)GPIOG_BASEADDR)
#define GPIOH ((GPIO_RegDef_t*)GPIOH_BASEADDR)

#define RCC   ((RCC_RegDef_t*)RCC_BASEADDR)

#define EXTI  ((EXTI_RegDef_t*)EXTI_BASEADDR)

#define SYSCFG  ((SYSCFG_RegDef_t*)SYSCFG_BASEADDR)

#define SPI1 ((SPI_RegDef_t*)SPI1_BASEADDR)
#define SPI2 ((SPI_RegDef_t*)SPI2_BASEADDR)
#define SPI3 ((SPI_RegDef_t*)SPI3_BASEADDR)
#define SPI4 ((SPI_RegDef_t*)SPI4_BASEADDR)

/*
 * clock enable Macros for GPIOx peropherals
 * */

#define GPIOA_PCLK_EN() (RCC->AHB1ENR |= (1 << 0))
#define GPIOB_PCLK_EN() (RCC->AHB1ENR |= (1 << 1))
#define GPIOC_PCLK_EN() (RCC->AHB1ENR |= (1 << 2))
#define GPIOD_PCLK_EN() (RCC->AHB1ENR |= (1 << 3))
#define GPIOE_PCLK_EN() (RCC->AHB1ENR |= (1 << 4))
#define GPIOF_PCLK_EN() (RCC->AHB1ENR |= (1 << 5))
#define GPIOG_PCLK_EN() (RCC->AHB1ENR |= (1 << 6))
#define GPIOH_PCLK_EN() (RCC->AHB1ENR |= (1 << 7))

/*
 * clock enable for I2Cx peripherals
 * */
#define I2C1_PCLK_EN() (RCC-> APB1ENR |= (1 << 21) )
#define I2C2_PCLK_EN() (RCC-> APB1ENR |= (1 << 22) )
#define I2C3_PCLK_EN() (RCC-> APB1ENR |= (1 << 23) )

/*
 * clock enable for SPIx peripherals
 * */
#define SPI1_PCLK_EN() (RCC-> APB2ENR |= (1 << 12) )
#define SPI2_PCLK_EN() (RCC-> APB1ENR |= (1 << 14) )
#define SPI3_PCLK_EN() (RCC-> APB1ENR |= (1 << 15) )
#define SPI4_PCLK_EN() (RCC-> APB2ENR |= (1 << 13) )

/*
 * clock enable for UARTx peripherals
 * */
#define UART4_PCLK_EN() (RCC->APB1ENR |= (1 << 19))
#define UART5_PCLK_EN() (RCC->APB1ENR |= (1 << 20))
#define USART1_PCLK_EN() (RCC->APB2ENR |= (1 << 4))
#define USART2_PCLK_EN() (RCC->APB1ENR |= (1 << 17))
#define USART3_PCLK_EN() (RCC->APB1ENR |= (1 << 18))
#define USART6_PCLK_EN() (RCC->APB2ENR |= (1 << 5))

/*
 * clock enable for SYSCFGx peripherals
 * */
#define SYSCFG_PCLK_EN() (RCC->APB2ENR |= (1 << 14))

/*
 * clock Disable for SYSCFGx peripherals
 * */
#define SYSCFG_PCLK_DIS() (RCC->APB2ENR &= ~(1 << 14))

/*
 * clock Disable Macros for GPIOx peropherals
 * */

#define GPIOA_PCLK_DIS() (RCC->AHB1ENR &= ~(1 << 0))
#define GPIOB_PCLK_DIS() (RCC->AHB1ENR &= ~(1 << 1))
#define GPIOC_PCLK_DIS() (RCC->AHB1ENR &= ~(1 << 2))
#define GPIOD_PCLK_DIS() (RCC->AHB1ENR &= ~(1 << 3))
#define GPIOE_PCLK_DIS() (RCC->AHB1ENR &= ~(1 << 4))
#define GPIOF_PCLK_DIS() (RCC->AHB1ENR &= ~(1 << 5))
#define GPIOG_PCLK_DIS() (RCC->AHB1ENR &= ~(1 << 6))
#define GPIOH_PCLK_DIS() (RCC->AHB1ENR &= ~(1 << 7))

/*
 * clock Disable for I2Cx peripherals
 * */
#define I2C1_PCLK_DIS() (RCC-> APB1ENR &= ~(1 << 21) )
#define I2C2_PCLK_DIS() (RCC-> APB1ENR &= ~(1 << 22) )
#define I2C3_PCLK_DIS() (RCC-> APB1ENR &= ~(1 << 23) )

/*
 * clock Disable for SPIx peripherals
 * */
#define SPI1_PCLK_DIS() (RCC-> APB2ENR &= ~(1 << 12) )
#define SPI2_PCLK_DIS() (RCC-> APB1ENR &= ~(1 << 14) )
#define SPI3_PCLK_DIS() (RCC-> APB1ENR &= ~(1 << 15) )
#define SPI4_PCLK_DIS() (RCC-> APB2ENR &= ~(1 << 13) )

/*
 * clock Disable for UARTx peripherals
 * */
#define UART4_PCLK_DIS() (RCC->APB1ENR &= ~(1 << 19))
#define UART5_PCLK_DIS() (RCC->APB1ENR &= ~(1 << 20))
#define USART1_PCLK_DIS() (RCC->APB2ENR &= ~(1 << 4))
#define USART2_PCLK_DIS() (RCC->APB1ENR &= ~(1 << 17))
#define USART3_PCLK_DIS() (RCC->APB1ENR &= ~(1 << 18))
#define USART6_PCLK_DIS() (RCC->APB2ENR &= ~(1 << 5))

/*Macros to reset GPIOx peripherals*/
#define GPIOA_REG_RESET()  do { RCC->AHB1RSTR |= (1U << 0); RCC->AHB1RSTR &= ~(1U << 0); } while(0)
#define GPIOB_REG_RESET()  do { RCC->AHB1RSTR |= (1U << 1); RCC->AHB1RSTR &= ~(1U << 1); } while(0)
#define GPIOC_REG_RESET()  do { RCC->AHB1RSTR |= (1U << 2); RCC->AHB1RSTR &= ~(1U << 2); } while(0)
#define GPIOD_REG_RESET()  do { RCC->AHB1RSTR |= (1U << 3); RCC->AHB1RSTR &= ~(1U << 3); } while(0)
#define GPIOE_REG_RESET()  do { RCC->AHB1RSTR |= (1U << 4); RCC->AHB1RSTR &= ~(1U << 4); } while(0)
#define GPIOF_REG_RESET()  do { RCC->AHB1RSTR |= (1U << 5); RCC->AHB1RSTR &= ~(1U << 5); } while(0)
#define GPIOG_REG_RESET()  do { RCC->AHB1RSTR |= (1U << 6); RCC->AHB1RSTR &= ~(1U << 6); } while(0)
#define GPIOH_REG_RESET()  do { RCC->AHB1RSTR |= (1U << 7); RCC->AHB1RSTR &= ~(1U << 7); } while(0)

/*Macros to reset SPIx peripherals*/
#define SPI1_REG_RESET()  do { RCC->APB2RSTR |= (1U << 12); RCC->APB2RSTR &= ~(1U << 12); } while(0)
#define SPI2_REG_RESET()  do { RCC->APB1RSTR |= (1U << 14); RCC->APB1RSTR &= ~(1U << 14); } while(0)
#define SPI3_REG_RESET()  do { RCC->APB1RSTR |= (1U << 15); RCC->APB1RSTR &= ~(1U << 15); } while(0)
#define SPI4_REG_RESET()  do { RCC->APB2RSTR |= (1U << 13); RCC->APB2RSTR &= ~(1U << 13); } while(0)


/*
 * This macros returns a code (between 0 to 7) for a given GPIO bases address
 * */
#define GPIO_BASEADDR_TO_CODE(x)  (x == GPIOA) ? 0 : \
                                  (x == GPIOB) ? 1 : \
                                  (x == GPIOC) ? 2 : \
                                  (x == GPIOD) ? 3 : \
                                  (x == GPIOE) ? 4 : \
                                  (x == GPIOF) ? 5 : \
                                  (x == GPIOG) ? 6 : \
                                  (x == GPIOH) ? 7 : 0

/*some Generic Macros*/
#define ENABLE 			1
#define DISABLE 		0
#define SET 			ENABLE
#define RESET 			DISABLE
#define GPIO_PIN_SET 	SET
#define GPIO_PIN_RESET	RESET
#define FLAG_SET        SET
#define FLAG_RESET      RESET

/*IRQ NO for Different EXTI Lines*/
#define IRQ_NO_EXTI0          6
#define IRQ_NO_EXTI1   	      7
#define IRQ_NO_EXTI2    	  8
#define IRQ_NO_EXTI3    	  9
#define IRQ_NO_EXTI4    	  10
#define IRQ_NO_EXTI9_5        27
#define IRQ_NO_EXTI15_10      40

#define IRQ_NO_SPI1           35
#define IRQ_NO_SPI1           36
#define IRQ_NO_SPI1           51
#define IRQ_NO_SPI1           84


/*Macros for all possible priorities */
#define NVIC_IRQ_PRI0         0
#define NVIC_IRQ_PRI15        15


/************************ SPI_CR1 REGISTER BIT POSITIONS ************************/

#define SPI_CR1_BIDIMODE      15U
#define SPI_CR1_BIDIOE        14U
#define SPI_CR1_CRCEN         13U
#define SPI_CR1_CRCNEXT       12U
#define SPI_CR1_DFF           11U
#define SPI_CR1_RXONLY        10U
#define SPI_CR1_SSM            9U
#define SPI_CR1_SSI            8U
#define SPI_CR1_LSBFIRST       7U
#define SPI_CR1_SPE            6U
#define SPI_CR1_BR             3U
#define SPI_CR1_MSTR           2U
#define SPI_CR1_CPOL           1U
#define SPI_CR1_CPHA           0U

/************************ SPI_CR2 REGISTER BIT POSITIONS ************************/

#define SPI_CR2_TXEIE       7U
#define SPI_CR2_RXNEIE      6U
#define SPI_CR2_ERRIE       5U
#define SPI_CR2_FRF         4U
#define SPI_CR2_SSOE        2U
#define SPI_CR2_TXDMAEN     1U
#define SPI_CR2_RXDMAEN     0U

/************************ SPI_SR REGISTER BIT POSITIONS ************************/

#define SPI_SR_FRE          8U
#define SPI_SR_BSY          7U
#define SPI_SR_OVR          6U
#define SPI_SR_MODF         5U
#define SPI_SR_CRCERR       4U
#define SPI_SR_UDR          3U
#define SPI_SR_CHSIDE       2U
#define SPI_SR_TXE          1U
#define SPI_SR_RXNE         0U

#include "stm32f446xx_gpio_driver.h"
#include "stm32f446xx_spi_driver.h"

#endif /* INC_STM32F446XX_H_ */
