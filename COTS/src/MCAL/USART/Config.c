#include "MCAL/USART/Config.h"

/* # USART Configuration */
const USART_Config_t USART_Config =
{
    .Oversampling = USART_OVERSAMPLING_16,
    .BaudRate     = 9600U,
    .DataBits     = USART_DATA_8_BITS,
    .Parity       = no_parity,
    .Stop_Bit     = stop_1
};

/* # Received Character */
volatile u8 ReceivedByte = 0U;