#ifndef USART_INTERFACE_H_
#define USART_INTERFACE_H_
#include "STD_TYPES.h"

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

typedef enum{
    even=0,
    odd=1,
    no_parity=2
    
}USART_Parity_t;

typedef enum{
    stop_05 =0,
    stop_1 =1,
    stop_2 =2
    
}USART_Stop_Bit_t;

typedef struct
{
    USART_Oversampling_t Oversampling;
    u32 BaudRate;
    USART_DataBits_t DataBits;
    USART_Parity_t Parity;
    USART_Stop_Bit_t Stop_Bit;
} USART_Config_t;

Std_ReturnType Mcal_USART1_enuGPIOConfig(void);
Std_ReturnType Mcal_USART_INTT(
    const USART_Config_t *Copy_pstrConfig
);
void USART1_Enable(void);

Std_ReturnType Mcal_USART1_Transmit_IT(u8 Copy_u8Data);

Std_ReturnType Mcal_USART1_Receive_IT(u8 *Copy_pu8Data);

void USART1_IRQ_Callback(void);
#endif