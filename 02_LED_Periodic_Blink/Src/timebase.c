#include "timebase.h"

#include "stm32f401xe.h"

// Atomic if 32-bit for the Cortex M4 atomic,
// for 64-bit additional precautions necessary
volatile uint32_t tick = 0;


void SysTick_Handler(void) {
    tick++;
}


void set_system_clock_source() {
    RCC->CR |= RCC_CR_HSEON;

    while (!(RCC->CR & RCC_CR_HSERDY)) {
        // Wait for HSE to stabilize
    }

    // Clear bits of current clock source
    RCC->CFGR &= ~RCC_CFGR_SW;
    // Set to HSE
    RCC->CFGR |= RCC_CFGR_SW_HSE;

    while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_HSE) {
        // Wait for confirmation that HSE has been set
    }
}


void timebase_init() {
    set_system_clock_source(); 

    // HSI is 16MHz
    // SysTick->LOAD = 16000 - 1;  // 1ms

    // HSE is 8Mhz
    SysTick->LOAD = 8000 - 1;  // 1ms
    SysTick->VAL = 0;
    SysTick->CTRL = SysTick_CTRL_ENABLE_Msk
                  | SysTick_CTRL_TICKINT_Msk
                  | SysTick_CTRL_CLKSOURCE_Msk;
}


/** 
 * HSE Crystal - External crystal/ceramic resonator
 *
 * RCC-> CR = RCC_CR_HSEON_Msk;
 * HSERDY flag in RCC_CR indicates if high-speed external
 * oscillator is stable or not.
 *
 * Clock is not released until bit is set by hardware.
 *
 * Interrupt can be generated if enabled in RCC_CIR
 * RCC->CIR = RCC_CIR_HSERDYF_Msk
 * RCC->CIR |= RCC_CIR_HSERDYC_Msk  // Clear the HSERDYF bit
 */


uint32_t get_current_time_ms() {
    return tick;
}

void timer_start(timer_t *timer, const uint32_t length) {
    timer->start = get_current_time_ms();
    timer->length = length;
}

bool timer_expired(const timer_t *timer) {
    const uint32_t now = get_current_time_ms();
    return ((now - timer->start) >= timer->length);
}
