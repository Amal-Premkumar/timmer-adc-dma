#include "stm32f407.h"

#define BUFFER_SIZE 10

volatile uint16_t adc_buffer[BUFFER_SIZE];
volatile uint8_t dma_complete = 0;

void system_clock_config(void) {
    // Turn on HSE
    RCC->CR |= RCC_CR_HSEON;
    while (!(RCC->CR & RCC_CR_HSERDY));

    // Flash wait states for 168MHz
    FLASH->ACR = FLASH_ACR_LATENCY_5WS | FLASH_ACR_ICEN |
                 FLASH_ACR_DCEN | FLASH_ACR_PRFTEN;

    // PLL: 8MHz * 336 / 8 / 2 = 168MHz
    RCC->PLLCFGR = (8 << 0) | (336 << 6) | (0 << 16) |
                   RCC_PLLCFGR_PLLSRC_HSE | (7 << 24);

    RCC->CR |= RCC_CR_PLLON;
    while (!(RCC->CR & RCC_CR_PLLRDY));

    // Bus dividers
    RCC->CFGR = RCC_CFGR_HPRE_DIV1 | RCC_CFGR_PPRE1_DIV4 | RCC_CFGR_PPRE2_DIV2;

    // Switch to PLL
    RCC->CFGR |= RCC_CFGR_SW_PLL;
    while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL);
}

void peripheral_clock_enable(void) {
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_DMA2EN;
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
    RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;
}

void timer_init(void) {
    // 84MHz / 8400 / 100 = 100Hz
    TIM2->PSC = 8399;
    TIM2->ARR = 99;
    TIM2->CR2 |= (2 << 4);  // TRGO on update
    TIM2->CR1 |= (1 << 0);  // start
}

void adc_init(void) {
    GPIOA->MODER |= (3 << 0);  // PA0 analog

    ADC1->CR1 = 0;
    ADC1->CR2 = (1 << 28) |     // rising edge
                (6 << 24) |      // TIM2 TRGO
                (1 << 8) |       // DMA
                (1 << 9);        // DDS

    ADC1->SMPR2 = (3 << 0);
    ADC1->SQR1 = 0;
    ADC1->SQR3 = 0;

    ADC1->CR2 |= (1 << 0);
}

void dma_init(void) {
    DMA2_Stream0->CR = 0;
    while (DMA2_Stream0->CR & 1);

    DMA2->LIFCR = 0x3F;

    DMA2_Stream0->PAR = (uint32_t)&(ADC1->DR);
    DMA2_Stream0->M0AR = (uint32_t)adc_buffer;
    DMA2_Stream0->NDTR = BUFFER_SIZE;

    DMA2_Stream0->CR = (0 << 25) | (1 << 13) | (1 << 11) |
                       (1 << 10) | (1 << 8) | (1 << 4) | (1 << 0);

    NVIC_ISER1 |= (1UL << 24);  // IRQ 56
}

void itm_init(void) {
    DEMCR |= (1 << 24);
    ITM_TER = 0x00000001;
    ITM_TCR = 0x0001000D;
    DWT_CTRL |= 1;
}

void itm_putchar(char c) {
    while (!(ITM_STIM0 & 1));
    ITM_STIM0 = c;
}

void itm_puts(const char *s) {
    while (*s) itm_putchar(*s++);
}

void itm_send_uint(uint16_t value) {
    char buf[6];
    int i = 0;

    if (value == 0) {
        itm_putchar('0');
        return;
    }

    while (value > 0) {
        buf[i++] = '0' + (value % 10);
        value /= 10;
    }

    while (i > 0) {
        itm_putchar(buf[--i]);
    }
}

int _write(int file, char *ptr, int len) {
    (void)file;
    for (int i = 0; i < len; i++) {
        itm_putchar(ptr[i]);
    }
    return len;
}

void DMA2_Stream0_IRQHandler(void) {
    if (DMA2->LISR & (1 << 5)) {
        DMA2->LIFCR = (1 << 5);
        dma_complete = 1;
    }
}

int main(void) {
    system_clock_config();
    itm_init();

    itm_puts("\n=== ADC-DMA System ===\n");
    itm_puts("Sampling at 100Hz\n\n");

    peripheral_clock_enable();
    timer_init();
    adc_init();
    dma_init();

    uint32_t cnt = 0;

    while (1) {
        if (dma_complete) {
            dma_complete = 0;
            cnt++;

            itm_puts("Transfer #");
            itm_send_uint(cnt);
            itm_puts("\n");

            for (int i = 0; i < BUFFER_SIZE; i++) {
                itm_puts("  [");
                itm_send_uint(i);
                itm_puts("]: ");
                itm_send_uint(adc_buffer[i]);

                uint32_t mv = ((uint32_t)adc_buffer[i] * 3300) / 4095;
                itm_puts("  (");
                itm_send_uint(mv / 1000);
                itm_putchar('.');

                uint32_t frac = mv % 1000;
                if (frac < 100) itm_putchar('0');
                if (frac < 10) itm_putchar('0');
                itm_send_uint(frac);

                itm_puts("V)\n");
            }
            itm_putchar('\n');
        }
    }
}
