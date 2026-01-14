/*
 * stm32f407.h
 *
 *  Created on: Jan 14, 2026
 *      Author: Amal
 */

#ifndef STM32F407_H_
#define STM32F407_H_

#include <stdint.h>

// Base addresses - figured these out from the datasheet
#define PERIPH_BASE           0x40000000UL
#define APB1PERIPH_BASE       PERIPH_BASE
#define APB2PERIPH_BASE       (PERIPH_BASE + 0x00010000UL)
#define AHB1PERIPH_BASE       (PERIPH_BASE + 0x00020000UL)

// Peripherals we need
#define TIM2_BASE             (APB1PERIPH_BASE + 0x0000UL)
#define ADC1_BASE             (APB2PERIPH_BASE + 0x2000UL)
#define GPIOA_BASE            (AHB1PERIPH_BASE + 0x0000UL)
#define RCC_BASE              (AHB1PERIPH_BASE + 0x3800UL)
#define FLASH_R_BASE          (AHB1PERIPH_BASE + 0x3C00UL)
#define DMA2_BASE             (AHB1PERIPH_BASE + 0x6400UL)
#define DMA2_Stream0_BASE     (DMA2_BASE + 0x010UL)

// ITM stuff for debugging
#define ITM_BASE              0xE0000000UL
#define DWT_BASE              0xE0001000UL
#define DEMCR_BASE            0xE000EDFCUL
#define NVIC_BASE             0xE000E100UL

/* RCC registers */
typedef struct {
    volatile uint32_t CR;
    volatile uint32_t PLLCFGR;
    volatile uint32_t CFGR;
    volatile uint32_t CIR;
    volatile uint32_t AHB1RSTR;
    volatile uint32_t AHB2RSTR;
    volatile uint32_t AHB3RSTR;
    uint32_t RESERVED0;
    volatile uint32_t APB1RSTR;
    volatile uint32_t APB2RSTR;
    uint32_t RESERVED1[2];
    volatile uint32_t AHB1ENR;
    volatile uint32_t AHB2ENR;
    volatile uint32_t AHB3ENR;
    uint32_t RESERVED2;
    volatile uint32_t APB1ENR;
    volatile uint32_t APB2ENR;
} RCC_TypeDef;

// GPIO structure
typedef struct {
    volatile uint32_t MODER;
    volatile uint32_t OTYPER;
    volatile uint32_t OSPEEDR;
    volatile uint32_t PUPDR;
    volatile uint32_t IDR;
    volatile uint32_t ODR;
    volatile uint32_t BSRR;
    volatile uint32_t LCKR;
    volatile uint32_t AFR[2];
} GPIO_TypeDef;

/* Timer */
typedef struct {
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t SMCR;
    volatile uint32_t DIER;
    volatile uint32_t SR;
    volatile uint32_t EGR;
    volatile uint32_t CCMR1;
    volatile uint32_t CCMR2;
    volatile uint32_t CCER;
    volatile uint32_t CNT;
    volatile uint32_t PSC;
    volatile uint32_t ARR;
    uint32_t RESERVED1;
    volatile uint32_t CCR1;
    volatile uint32_t CCR2;
    volatile uint32_t CCR3;
    volatile uint32_t CCR4;
    uint32_t RESERVED2;
    volatile uint32_t DCR;
    volatile uint32_t DMAR;
} TIM_TypeDef;

// ADC
typedef struct {
    volatile uint32_t SR;
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t SMPR1;
    volatile uint32_t SMPR2;
    volatile uint32_t JOFR1;
    volatile uint32_t JOFR2;
    volatile uint32_t JOFR3;
    volatile uint32_t JOFR4;
    volatile uint32_t HTR;
    volatile uint32_t LTR;
    volatile uint32_t SQR1;
    volatile uint32_t SQR2;
    volatile uint32_t SQR3;
    volatile uint32_t JSQR;
    volatile uint32_t JDR1;
    volatile uint32_t JDR2;
    volatile uint32_t JDR3;
    volatile uint32_t JDR4;
    volatile uint32_t DR;
} ADC_TypeDef;

/* DMA Stream registers */
typedef struct {
    volatile uint32_t CR;
    volatile uint32_t NDTR;
    volatile uint32_t PAR;
    volatile uint32_t M0AR;
    volatile uint32_t M1AR;
    volatile uint32_t FCR;
} DMA_Stream_TypeDef;

// DMA controller
typedef struct {
    volatile uint32_t LISR;
    volatile uint32_t HISR;
    volatile uint32_t LIFCR;
    volatile uint32_t HIFCR;
} DMA_TypeDef;

/* Flash registers */
typedef struct {
    volatile uint32_t ACR;
    volatile uint32_t KEYR;
    volatile uint32_t OPTKEYR;
    volatile uint32_t SR;
    volatile uint32_t CR;
    volatile uint32_t OPTCR;
} FLASH_TypeDef;

// Peripheral pointers
#define RCC              ((RCC_TypeDef *) RCC_BASE)
#define GPIOA            ((GPIO_TypeDef *) GPIOA_BASE)
#define TIM2             ((TIM_TypeDef *) TIM2_BASE)
#define ADC1             ((ADC_TypeDef *) ADC1_BASE)
#define DMA2             ((DMA_TypeDef *) DMA2_BASE)
#define DMA2_Stream0     ((DMA_Stream_TypeDef *) DMA2_Stream0_BASE)
#define FLASH            ((FLASH_TypeDef *) FLASH_R_BASE)

// ITM registers for printf debugging
#define ITM_STIM0        (*(volatile uint32_t *)(ITM_BASE + 0x000))
#define ITM_TER          (*(volatile uint32_t *)(ITM_BASE + 0xE00))
#define ITM_TCR          (*(volatile uint32_t *)(ITM_BASE + 0xE80))
#define DWT_CTRL         (*(volatile uint32_t *)(DWT_BASE + 0x000))
#define DEMCR            (*(volatile uint32_t *)(DEMCR_BASE))
#define NVIC_ISER2       (*(volatile uint32_t *)(NVIC_BASE + 0x08))

// RCC bits - from reference manual pg 241
#define RCC_CR_HSEON                (1UL << 16)
#define RCC_CR_HSERDY               (1UL << 17)
#define RCC_CR_PLLON                (1UL << 24)
#define RCC_CR_PLLRDY               (1UL << 25)
#define RCC_PLLCFGR_PLLSRC_HSE      (1UL << 22)
#define RCC_CFGR_SW_PLL             (2UL << 0)
#define RCC_CFGR_SWS                (3UL << 2)
#define RCC_CFGR_SWS_PLL            (2UL << 2)
#define RCC_CFGR_HPRE_DIV1          (0UL << 4)
#define RCC_CFGR_PPRE1_DIV4         (5UL << 10)
#define RCC_CFGR_PPRE2_DIV2         (4UL << 13)
#define RCC_AHB1ENR_GPIOAEN         (1UL << 0)
#define RCC_AHB1ENR_DMA2EN          (1UL << 22)
#define RCC_APB1ENR_TIM2EN          (1UL << 0)
#define RCC_APB2ENR_ADC1EN          (1UL << 8)

// Flash wait states - critical!
#define FLASH_ACR_LATENCY_5WS       (5UL << 0)
#define FLASH_ACR_ICEN              (1UL << 9)
#define FLASH_ACR_DCEN              (1UL << 10)
#define FLASH_ACR_PRFTEN            (1UL << 8)

// Timer bits
#define TIM_CR1_CEN                 (1UL << 0)
#define TIM_CR2_MMS_UPDATE          (2UL << 4)  // This makes TRGO on update event

// ADC control bits
#define ADC_CR2_ADON                (1UL << 0)
#define ADC_CR2_EXTEN_RISING        (1UL << 28)
#define ADC_CR2_EXTSEL_TIM2_TRGO    (6UL << 24)  // External trigger from TIM2
#define ADC_CR2_DMA                 (1UL << 8)
#define ADC_CR2_DDS                 (1UL << 9)

/* DMA bits */
#define DMA_SxCR_EN                 (1UL << 0)
#define DMA_SxCR_TCIE               (1UL << 4)
#define DMA_SxCR_CIRC               (1UL << 8)
#define DMA_SxCR_MINC               (1UL << 10)
#define DMA_SxCR_PSIZE_16           (1UL << 11)
#define DMA_SxCR_MSIZE_16           (1UL << 13)
#define DMA_LISR_TCIF0              (1UL << 5)
#define DMA_LIFCR_CTCIF0            (1UL << 5)

//NVIC defines
#define NVIC_ISER0       (*(volatile uint32_t*)0xE000E100)
#define NVIC_ISER1       (*(volatile uint32_t*)0xE000E104)
#define NVIC_ISER2       (*(volatile uint32_t*)0xE000E108)
// ITM
#define DEMCR_TRCENA                (1UL << 24)

#define DMA2_Stream0_IRQn           56

// Function prototypes
void system_clock_config(void);
void peripheral_clock_enable(void);
void timer_init(void);
void adc_init(void);
void dma_init(void);
void itm_init(void);
void itm_putchar(char c);
void itm_puts(const char *s);
void itm_send_uint(uint16_t value);

static inline void nvic_enable_irq(uint8_t irq) {
    NVIC_ISER2 |= (1UL << (irq - 24));
}

#endif /* STM32F407_H_ */
