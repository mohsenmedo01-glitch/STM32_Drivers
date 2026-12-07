
#ifndef NVIC_INTERFACE_H_
#define NVIC_INTERFACE_H_

#include "STD_TYPES.h"

typedef enum
{
    NVIC_GROUP_16_SUB_0 = 3,
    NVIC_GROUP_8_SUB_2  = 4,
    NVIC_GROUP_4_SUB_4  = 5,
    NVIC_GROUP_2_SUB_8  = 6,
    NVIC_GROUP_0_SUB_16 = 7

} NVIC_PriorityGrouping_t;



typedef enum
{
    NVIC_WWDG_IRQ       = 0,
    NVIC_PVD_IRQ        = 1,
    NVIC_TAMP_STAMP_IRQ = 2,
    NVIC_RTC_WKUP_IRQ   = 3,
    NVIC_FLASH_IRQ      = 4,
    NVIC_RCC_IRQ        = 5,

    NVIC_EXTI0_IRQ      = 6,
    NVIC_EXTI1_IRQ      = 7,
    NVIC_EXTI2_IRQ      = 8,
    NVIC_EXTI3_IRQ      = 9,
    NVIC_EXTI4_IRQ      = 10,

    NVIC_DMA1_STREAM0_IRQ = 11,
    NVIC_DMA1_STREAM1_IRQ = 12,
    NVIC_DMA1_STREAM2_IRQ = 13,
    NVIC_DMA1_STREAM3_IRQ = 14,
    NVIC_DMA1_STREAM4_IRQ = 15,
    NVIC_DMA1_STREAM5_IRQ = 16,
    NVIC_DMA1_STREAM6_IRQ = 17,

    NVIC_ADC_IRQ        = 18,

    NVIC_EXTI9_5_IRQ    = 23,

    NVIC_TIM1_BRK_TIM9_IRQ     = 24,
    NVIC_TIM1_UP_TIM10_IRQ     = 25,
    NVIC_TIM1_TRG_COM_TIM11_IRQ = 26,
    NVIC_TIM1_CC_IRQ          = 27,
    NVIC_TIM2_IRQ             = 28,
    NVIC_TIM3_IRQ             = 29,
    NVIC_TIM4_IRQ             = 30,

    NVIC_I2C1_EV_IRQ    = 31,
    NVIC_I2C1_ER_IRQ    = 32,
    NVIC_I2C2_EV_IRQ    = 33,
    NVIC_I2C2_ER_IRQ    = 34,

    NVIC_SPI1_IRQ       = 35,
    NVIC_SPI2_IRQ       = 36,

    NVIC_USART1_IRQ     = 37,
    NVIC_USART2_IRQ     = 38,

    NVIC_EXTI15_10_IRQ  = 40,
    NVIC_RTC_ALARM_IRQ  = 41,
    NVIC_OTG_FS_WKUP_IRQ = 42,

    NVIC_DMA1_STREAM7_IRQ = 47,

    NVIC_SDIO_IRQ       = 49,
    NVIC_TIM5_IRQ       = 50,
    NVIC_SPI3_IRQ       = 51,

    NVIC_DMA2_STREAM0_IRQ = 56,
    NVIC_DMA2_STREAM1_IRQ = 57,
    NVIC_DMA2_STREAM2_IRQ = 58,
    NVIC_DMA2_STREAM3_IRQ = 59,
    NVIC_DMA2_STREAM4_IRQ = 60,

    NVIC_OTG_FS_IRQ     = 67,

    NVIC_DMA2_STREAM5_IRQ = 68,
    NVIC_DMA2_STREAM6_IRQ = 69,
    NVIC_DMA2_STREAM7_IRQ = 70,

    NVIC_USART6_IRQ     = 71,
    NVIC_I2C3_EV_IRQ    = 72,
    NVIC_I2C3_ER_IRQ    = 73,

    NVIC_FPU_IRQ        = 81,
    NVIC_SPI4_IRQ       = 84

} NVIC_IRQ_t;


/* ========== NVIC Functions ========== */

Std_ReturnType Mcal_NVIC_EnableIRQ(u8 Copy_u8IRQNumber);
Std_ReturnType Mcal_NVIC_DisableIRQ(u8 Copy_u8IRQNumber);
Std_ReturnType Mcal_NVIC_SetPendingIRQ(u8 Copy_u8IRQNumber);
u32            Mcal_NVIC_GetPendingIRQ(u8 Copy_u8IRQNumber, u32 *Copy_pu32PendingStatus);     
Std_ReturnType Mcal_NVIC_Set_SubPriority( NVIC_IRQ_t Copy_enuIRQ, u8 Copy_u8SubGroup);
Std_ReturnType Mcal_NVIC_SetPriority( NVIC_IRQ_t Copy_enuIRQ, NVIC_PriorityGrouping_t Copy_enuGrouping, u8 Copy_u8Group, u8 Copy_u8SubGroup);
void USART1_IRQHandler(void);
#endif

