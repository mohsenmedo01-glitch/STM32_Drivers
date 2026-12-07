
#ifndef USART_DMA_INTERFACE_H_
#define USART_DMA_INTERFACE_H_

#include "STD_TYPES.h"


/* ================= ENUMS ================= */

typedef enum
{
    USART_OVERSAMPLING_16 = 0,
    USART_OVERSAMPLING_8  = 1

} USART_Oversampling_t;


typedef enum
{
    USART_DATA_8_BITS = 0,
    USART_DATA_9_BITS = 1

} USART_DataBits_t;


typedef enum
{
    even = 0,
    odd = 1,
    no_parity = 2

} USART_Parity_t;


typedef enum
{
    stop_05 = 0,
    stop_1  = 1,
    stop_2  = 2

} USART_Stop_Bit_t;


/* ================= CONFIGURATION STRUCT ================= */

typedef struct
{
    USART_Oversampling_t Oversampling;

    u32 BaudRate;

    USART_DataBits_t DataBits;

    USART_Parity_t Parity;

    USART_Stop_Bit_t Stop_Bit;

} USART_Config_t;


/* ================= APIs ================= */

/* # GPIO Configuration */

Std_ReturnType Mcal_USART1_enuGPIOConfig(void);


/* # USART Initialization */

Std_ReturnType Mcal_USARTWithDma_Init(
    const USART_Config_t *Copy_pstrConfig
);


/* # USART Enable */

void USART1_Enable(void);


/* # Transmit Buffer Using DMA */

Std_ReturnType Mcal_USART1_Transmit_DMA(
    const u8 *Copy_pu8Data,
    u16 Copy_u16Size
);


/* # Receive Buffer Using DMA */

Std_ReturnType Mcal_USART1_Receive_DMA(
    u8 *Copy_pu8Data,
    u16 Copy_u16Size
);


/* # Check Busy State */

u8 Mcal_USART1_DMA_IsTxBusy(void);

u8 Mcal_USART1_DMA_IsRxBusy(void);


#endif
