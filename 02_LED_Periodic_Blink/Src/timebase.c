#include "timebase.h"

#include "stm32f401xe.h"

// Atomic if 32-bit for the Cortex M4 atomic,
// for 64-bit additional precautions necessary
static volatile uint32_t tick = 0;


void SysTick_Handler(void) {
    tick++;
}


static void set_system_clock_source(
    const uint32_t source, 
    const uint32_t ready_flag, 
    const uint32_t sw_flag, 
    const uint32_t selected_flag) {

    RCC->CR |= source;

    while (!(RCC->CR & ready_flag)) {
        // Wait for clock to stabilize
    }

    // Clear bits of current clock source
    RCC->CFGR &= ~RCC_CFGR_SW;
    // Set to selected clock
    RCC->CFGR |= sw_flag;

    while ((RCC->CFGR & RCC_CFGR_SWS) != selected_flag) {
        // Wait for confirmation that HSE has been set
    }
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
static void set_hse_system_clock_source(void) {
    // HSE is 8Mhz
    SysTick->LOAD = 8000 - 1;  // 1ms

    set_system_clock_source(
        RCC_CR_HSEON, 
        RCC_CR_HSERDY, 
        RCC_CFGR_SW_HSE,
        RCC_CFGR_SWS_HSE
    );
}


static void set_hsi_system_clock_source(void) {
    // HSI is 16MHz
    SysTick->LOAD = 16000 - 1;  // 1ms

    set_system_clock_source(
        RCC_CR_HSION, 
        RCC_CR_HSIRDY, 
        RCC_CFGR_SW_HSI,
        RCC_CFGR_SWS_HSI
    );
}


void timebase_init(const sys_clock_t sys_clock) {
    if (sys_clock == SYS_CLOCK_HSE) {
        set_hse_system_clock_source(); 
    } else {  // default to HSI
        set_hsi_system_clock_source(); 
    }

    SysTick->VAL = 0;
    SysTick->CTRL = SysTick_CTRL_ENABLE_Msk
                  | SysTick_CTRL_TICKINT_Msk
                  | SysTick_CTRL_CLKSOURCE_Msk;
}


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
