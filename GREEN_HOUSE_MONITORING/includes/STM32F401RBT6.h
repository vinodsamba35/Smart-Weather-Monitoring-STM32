/***************************************************************
 *                 STM32F401RBT6.h
 *             Register Address Definitions
 ***************************************************************/


/***************************************************************
 *                         RCC
 ***************************************************************/

#define RCC_BASE            0x40023800

#define RCC_AHB1ENR        (*(volatile unsigned int *)(RCC_BASE + 0x30))
#define RCC_AHB2ENR        (*(volatile unsigned int *)(RCC_BASE + 0x34))
#define RCC_APB1ENR        (*(volatile unsigned int *)(RCC_BASE + 0x40))
#define RCC_APB2ENR        (*(volatile unsigned int *)(RCC_BASE + 0x44))


/***************************************************************
 *                         GPIO
 ***************************************************************/

#define GPIOA_BASE         0x40020000
#define GPIOB_BASE         0x40020400
#define GPIOC_BASE         0x40020800
#define GPIOH_BASE         0x40021C00


/*---------------------- GPIO MODER ---------------------------*/

#define GPIOA_MODER        (*(volatile unsigned int *)(GPIOA_BASE + 0x00))
#define GPIOB_MODER        (*(volatile unsigned int *)(GPIOB_BASE + 0x00))
#define GPIOC_MODER        (*(volatile unsigned int *)(GPIOC_BASE + 0x00))
#define GPIOH_MODER        (*(volatile unsigned int *)(GPIOH_BASE + 0x00))
	
#define GPIOB_OTYPER    (*(volatile unsigned int *)(GPIOB_BASE + 0x04U))
#define GPIOB_OSPEEDR   (*(volatile unsigned int *)(GPIOB_BASE + 0x08U))
	
#define GPIOA_OTYPER    (*(volatile unsigned int *)(GPIOA_BASE + 0x04U))


/*---------------------- GPIO IDR -----------------------------*/

#define GPIOA_IDR         (*(volatile unsigned int *)(GPIOA_BASE + 0x10))
#define GPIOB_IDR         (*(volatile unsigned int *)(GPIOB_BASE + 0x10))
#define GPIOC_IDR         (*(volatile unsigned int *)(GPIOC_BASE + 0x10))
#define GPIOH_IDR         (*(volatile unsigned int *)(GPIOH_BASE + 0x10))


/*---------------------- GPIO ODR -----------------------------*/

#define GPIOA_ODR         (*(volatile unsigned int *)(GPIOA_BASE + 0x14))
#define GPIOB_ODR         (*(volatile unsigned int *)(GPIOB_BASE + 0x14))
#define GPIOC_ODR         (*(volatile unsigned int *)(GPIOC_BASE + 0x14))
#define GPIOH_ODR         (*(volatile unsigned int *)(GPIOH_BASE + 0x14))


/*---------------------- GPIO PUPDR ---------------------------*/

#define GPIOA_PUPDR       (*(volatile unsigned int *)(GPIOA_BASE + 0x0C))
#define GPIOB_PUPDR       (*(volatile unsigned int *)(GPIOB_BASE + 0x0C))
#define GPIOC_PUPDR       (*(volatile unsigned int *)(GPIOC_BASE + 0x0C))
#define GPIOH_PUPDR       (*(volatile unsigned int *)(GPIOH_BASE + 0x0C))


/*---------------------- GPIO AFRL ----------------------------*/

#define GPIOA_AFRL        (*(volatile unsigned int *)(GPIOA_BASE + 0x20))
#define GPIOC_AFRL        (*(volatile unsigned int *)(GPIOC_BASE + 0x20))


/***************************************************************
 *                       SYSTICK
 ***************************************************************/

#define STK_CTRL          (*(volatile unsigned int *)0xE000E010)
#define STK_LOAD          (*(volatile unsigned int *)0xE000E014)
#define STK_VAL           (*(volatile unsigned int *)0xE000E018)
#define STK_CALIB         (*(volatile unsigned int *)0xE000E01C)


/***************************************************************
 *                         ADC1
 ***************************************************************/

#define ADC_BASE          0x40012000


/*---------------------- ADC Status ----------------------------*/

#define ADC_SR            (*(volatile unsigned int *)(ADC_BASE + 0x00))


/*---------------------- ADC Control ---------------------------*/

#define ADC_CR1           (*(volatile unsigned int *)(ADC_BASE + 0x04))
#define ADC_CR2           (*(volatile unsigned int *)(ADC_BASE + 0x08))


/*---------------------- ADC Sampling Time --------------------*/

#define ADC_SMPR1         (*(volatile unsigned int *)(ADC_BASE + 0x0C))


/*---------------------- ADC Regular Sequence -----------------*/

#define ADC_SQR1          (*(volatile unsigned int *)(ADC_BASE + 0x2C))
#define ADC_SQR3          (*(volatile unsigned int *)(ADC_BASE + 0x34))


/*---------------------- ADC Data -----------------------------*/

#define ADC_DR            (*(volatile unsigned int *)(ADC_BASE + 0x4C))


/***************************************************************
 *                  ADC COMMON CONTROL REGISTER
 *
 * ADC common registers start at ADC_BASE + 0x300
 * ADC_CCR offset = 0x04
 *
 * Therefore:
 * 0x40012000 + 0x300 + 0x04
 * = 0x40012304
 ***************************************************************/

#define ADC_CCR           (*(volatile unsigned int *)0x40012304)


/***************************************************************
 *                         NVIC
 ***************************************************************/

#define NVIC_ISER0        (*(volatile unsigned int *)0xE000E100)
#define NVIC_ISER2        (*(volatile unsigned int *)0xE000E108)


/***************************************************************
 *                         EXTI
 ***************************************************************/

#define EXTI_BASE         0x40013C00

#define EXTI_EMR          (*(volatile unsigned int *)(EXTI_BASE + 0x04))
#define EXTI_FTSR         (*(volatile unsigned int *)(EXTI_BASE + 0x0C))


/***************************************************************
 *                         USART2
 ***************************************************************/

#define USART2_BASE       0x40004400

#define USART2_SR         (*(volatile unsigned int *)(USART2_BASE + 0x00))
#define USART2_DR         (*(volatile unsigned int *)(USART2_BASE + 0x04))
#define USART2_BRR        (*(volatile unsigned int *)(USART2_BASE + 0x08))
#define USART2_CR1        (*(volatile unsigned int *)(USART2_BASE + 0x0C))


/***************************************************************
 *                         SPI1
 ***************************************************************/

#define SPI1_BASE         0x40013000

#define SPI1_CR1          (*(volatile unsigned int *)(SPI1_BASE + 0x00))
#define SPI1_CR2          (*(volatile unsigned int *)(SPI1_BASE + 0x04))
#define SPI1_SR           (*(volatile unsigned int *)(SPI1_BASE + 0x08))
#define SPI1_DR           (*(volatile unsigned int *)(SPI1_BASE + 0x0C))	


  /* DWT registers */
#define DEMCR         (*(volatile unsigned int *)0xE000EDFCU)
#define DWT_CTRL      (*(volatile unsigned int *)0xE0001000U)
#define DWT_CYCCNT    (*(volatile unsigned int *)0xE0001004U)


/***************************************************************
 *                         USART6
 ***************************************************************/

#define USART6_BASE       0x40011400U

#define USART6_SR          (*(volatile unsigned int *)(USART6_BASE + 0x00U))
#define USART6_DR          (*(volatile unsigned int *)(USART6_BASE + 0x04U))
#define USART6_BRR         (*(volatile unsigned int *)(USART6_BASE + 0x08U))
#define USART6_CR1         (*(volatile unsigned int *)(USART6_BASE + 0x0CU))
#define USART6_CR2         (*(volatile unsigned int *)(USART6_BASE + 0x10U))
#define USART6_CR3         (*(volatile unsigned int *)(USART6_BASE + 0x14U))