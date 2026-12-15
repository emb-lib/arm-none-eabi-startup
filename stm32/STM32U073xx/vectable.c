//******************************************************************************
//*
//*      STM32U073XX vector table
//*
//*      Version 1.2
//*
//*      Copyright (c) 2016-2026, emb-lib Project Team
//*
//*      This file is part of the arm-none-eabi-startup project.
//*      Visit https://github.com/emb-lib/arm-none-eabi-startup for new versions.
//*
//*      Permission is hereby granted, free of charge, to any person
//*      obtaining  a copy of this software and associated documentation
//*      files (the "Software"), to deal in the Software without restriction,
//*      including without limitation the rights to use, copy, modify, merge,
//*      publish, distribute, sublicense, and/or sell copies of the Software,
//*      and to permit persons to whom the Software is furnished to do so,
//*      subject to the following conditions:
//*
//*      The above copyright notice and this permission notice shall be included
//*      in all copies or substantial portions of the Software.
//*
//*      THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
//*      EXPRESS  OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
//*      MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
//*      IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY
//*      CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
//*      TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH
//*      THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
//*
//------------------------------------------------------------------------------

#include "exhandler.h"

//------------------------------------------------------------------------------
__attribute__ ((used))
__attribute__ ((section(".isr_vector")))
const __vector_table_t __vector_table =
{
    __top_of_stack,
    
    {
    Reset_Handler,

    //--------------------------------------------------------------------------
    //
    // Cortex-M core exceptions 
    // 
    NMI_Handler,
    HardFault_Handler,
    MemManage_Handler,
    BusFault_Handler,
    UsageFault_Handler,
    0,                          // Reserved
    0,                          // Reserved
    0,                          // Reserved
    0,                          // Reserved
    SVC_Handler,
    DebugMon_Handler,
    0,                          // Reserved
    PendSV_Handler,             // The OS context switch interrupt
    SysTick_Handler,            // The OS timer

    //--------------------------------------------------------------------------
    //
    // Peripheral interrupts
    // 
    WWDG_IWDG_IRQHandler,                           // Window WatchDog / Independent Watchdog Interrupt
    PVD_PVM_IRQHandler,                             // PVD through EXTI line detection
    RTC_TAMP_IRQHandler,                            // RTC/TAMP through the EXTI line
    FLASH_ECC_IRQHandler,                           // FLASH / ECC
    RCC_CRS_IRQHandler,                             // RCC / CRS
    EXTI0_1_IRQHandler,                             // EXTI Line[0:1]
    EXTI2_3_IRQHandler,                             // EXTI Line[2:3]
    EXTI4_15_IRQHandler,                            // EXTI Line[4:15]
    USB_DRD_FS_IRQHandler,                          // USB global interrupt through EXTI line detection
    DMA1_Channel1_IRQHandler,                       // DMA1 Channel1 interrupt
    DMA1_Channel2_3_IRQHandler,                     // DMA1 Channel2/Channel3 interrupt
    DMA1_Ch4_7_DMA2_Ch1_5_DMAMUX_OVR_IRQHandler,    // DMA1 Channel 4 to Channel 7, DMA2 Channel 1 to Channel 5, DMAMUX overrun
    ADC_COMP1_2_IRQHandler,                         // ADC and COMP1/COMP2 interrupts
    TIM1_BRK_UP_TRG_COM_IRQHandler,                 // TIM1 break, update, trigger, commutation, error, direction change  and index interrupts
    TIM1_CC_IRQHandler,                             // TIM1 Capture Compare interrupt
    TIM2_IRQHandler,                                // TIM2
    TIM3_IRQHandler,                                // TIM3
    TIM6_DAC_LPTIM1_IRQHandler,                     // TIM6 / DAC1&3 / LPTIM1 global interrupt
    TIM7_LPTIM2_IRQHandler,                         // TIM7 / LPTIM2 global interrupt
    TIM15_LPTIM3_IRQHandler,                        // TIM15 / LPTIM3 global interrupt
    TIM16_IRQHandler,                               // TIM16
    TSC_IRQHandler,                                 // TSC global interrupt
    LCD_IRQHandler,                                 // LCD global interrupt
    I2C1_IRQHandler,                                // I2C1 global interrupt
    I2C2_3_4_IRQHandler,                            // I2C2 / I2C3 / I2C4 global interrupt
    SPI1_IRQHandler,                                // SPI1 global interrupt
    SPI2_3_IRQHandler,                              // SPI2 /SPI3 global interrupt
    USART1_IRQHandler,                              // USART1 global interrupt
    USART2_LPUART2_IRQHandler,                      // USART2, LPUART 2 global interrupt
    USART3_LPUART1_IRQHandler,                      // USART3, LPUART 1 global interrupt
    USART4_LPUART3_IRQHandler,                      // USART4, LPUART 3 global interrupt
    RNG_CRYP_IRQHandler                             // RNG, CRYPTO global interrupt
    }
};
//------------------------------------------------------------------------------
__attribute__ ((noreturn))
static void default_handler() { for(;;) { } }
#ifndef NDEBUG
static void hf_handler()
{
    volatile int i = 0;         //  debug variable: set non-zero value to 
    while(!i) { }               //  return from handler - this figures out 
                                //  an address where HW fault raises
}
#endif // NDEBUG
//------------------------------------------------------------------------------
//
//   Default exception handlers
//
#ifdef NDEBUG

#pragma weak NMI_Handler        = default_handler
#pragma weak HardFault_Handler  = default_handler
#pragma weak MemManage_Handler  = default_handler
#pragma weak BusFault_Handler   = default_handler
#pragma weak UsageFault_Handler = default_handler
#pragma weak SVC_Handler        = default_handler
#pragma weak DebugMon_Handler   = default_handler
#pragma weak PendSV_Handler     = default_handler
#pragma weak SysTick_Handler    = default_handler

#else // NDEBUG

WEAK void NMI_Handler        ()  { default_handler(); }
WEAK void HardFault_Handler  ()  { hf_handler();      }
WEAK void MemManage_Handler  ()  { default_handler(); }
WEAK void BusFault_Handler   ()  { default_handler(); }
WEAK void UsageFault_Handler ()  { default_handler(); }
WEAK void SVC_Handler        ()  { default_handler(); }
WEAK void DebugMon_Handler   ()  { default_handler(); }
WEAK void PendSV_Handler     ()  { default_handler(); }
WEAK void SysTick_Handler    ()  { default_handler(); }

#endif // NDEBUG

//------------------------------------------------------------------------------
//
//   Default interrupt handlers
//
#ifdef NDEBUG

#pragma weak WWDG_IWDG_IRQHandler                        = default_handler
#pragma weak PVD_PVM_IRQHandler                          = default_handler
#pragma weak RTC_TAMP_IRQHandler                         = default_handler
#pragma weak FLASH_ECC_IRQHandler                        = default_handler
#pragma weak RCC_CRS_IRQHandler                          = default_handler
#pragma weak EXTI0_1_IRQHandler                          = default_handler
#pragma weak EXTI2_3_IRQHandler                          = default_handler
#pragma weak EXTI4_15_IRQHandler                         = default_handler
#pragma weak USB_DRD_FS_IRQHandler                       = default_handler
#pragma weak DMA1_Channel1_IRQHandler                    = default_handler
#pragma weak DMA1_Channel2_3_IRQHandler                  = default_handler
#pragma weak DMA1_Ch4_7_DMA2_Ch1_5_DMAMUX_OVR_IRQHandler = default_handler
#pragma weak ADC_COMP1_2_IRQHandler                      = default_handler
#pragma weak TIM1_BRK_UP_TRG_COM_IRQHandler              = default_handler
#pragma weak TIM1_CC_IRQHandler                          = default_handler
#pragma weak TIM2_IRQHandler                             = default_handler
#pragma weak TIM3_IRQHandler                             = default_handler
#pragma weak TIM6_DAC_LPTIM1_IRQHandler                  = default_handler
#pragma weak TIM7_LPTIM2_IRQHandler                      = default_handler
#pragma weak TIM15_LPTIM3_IRQHandler                     = default_handler
#pragma weak TIM16_IRQHandler                            = default_handler
#pragma weak TSC_IRQHandler                              = default_handler
#pragma weak LCD_IRQHandler                              = default_handler
#pragma weak I2C1_IRQHandler                             = default_handler
#pragma weak I2C2_3_4_IRQHandler                         = default_handler
#pragma weak SPI1_IRQHandler                             = default_handler
#pragma weak SPI2_3_IRQHandler                           = default_handler
#pragma weak USART1_IRQHandler                           = default_handler
#pragma weak USART2_LPUART2_IRQHandler                   = default_handler
#pragma weak USART3_LPUART1_IRQHandler                   = default_handler
#pragma weak USART4_LPUART3_IRQHandler                   = default_handler
#pragma weak RNG_CRYP_IRQHandler                         = default_handler

#else // NDEBUG

WEAK void WWDG_IWDG_IRQHandler                        ()  { default_handler(); }
WEAK void PVD_PVM_IRQHandler                          ()  { default_handler(); }
WEAK void RTC_TAMP_IRQHandler                         ()  { default_handler(); }
WEAK void FLASH_ECC_IRQHandler                        ()  { default_handler(); }
WEAK void RCC_CRS_IRQHandler                          ()  { default_handler(); }
WEAK void EXTI0_1_IRQHandler                          ()  { default_handler(); }
WEAK void EXTI2_3_IRQHandler                          ()  { default_handler(); }
WEAK void EXTI4_15_IRQHandler                         ()  { default_handler(); }
WEAK void USB_DRD_FS_IRQHandler                       ()  { default_handler(); }
WEAK void DMA1_Channel1_IRQHandler                    ()  { default_handler(); }
WEAK void DMA1_Channel2_3_IRQHandler                  ()  { default_handler(); }
WEAK void DMA1_Ch4_7_DMA2_Ch1_5_DMAMUX_OVR_IRQHandler ()  { default_handler(); }
WEAK void ADC_COMP1_2_IRQHandler                      ()  { default_handler(); }
WEAK void TIM1_BRK_UP_TRG_COM_IRQHandler              ()  { default_handler(); }
WEAK void TIM1_CC_IRQHandler                          ()  { default_handler(); }
WEAK void TIM2_IRQHandler                             ()  { default_handler(); }
WEAK void TIM3_IRQHandler                             ()  { default_handler(); }
WEAK void TIM6_DAC_LPTIM1_IRQHandler                  ()  { default_handler(); }
WEAK void TIM7_LPTIM2_IRQHandler                      ()  { default_handler(); }
WEAK void TIM15_LPTIM3_IRQHandler                     ()  { default_handler(); }
WEAK void TIM16_IRQHandler                            ()  { default_handler(); }
WEAK void TSC_IRQHandler                              ()  { default_handler(); }
WEAK void LCD_IRQHandler                              ()  { default_handler(); }
WEAK void I2C1_IRQHandler                             ()  { default_handler(); }
WEAK void I2C2_3_4_IRQHandler                         ()  { default_handler(); }
WEAK void SPI1_IRQHandler                             ()  { default_handler(); }
WEAK void SPI2_3_IRQHandler                           ()  { default_handler(); }
WEAK void USART1_IRQHandler                           ()  { default_handler(); }
WEAK void USART2_LPUART2_IRQHandler                   ()  { default_handler(); }
WEAK void USART3_LPUART1_IRQHandler                   ()  { default_handler(); }
WEAK void USART4_LPUART3_IRQHandler                   ()  { default_handler(); }
WEAK void RNG_CRYP_IRQHandler                         ()  { default_handler(); }

#endif // NDEBUG
//------------------------------------------------------------------------------
