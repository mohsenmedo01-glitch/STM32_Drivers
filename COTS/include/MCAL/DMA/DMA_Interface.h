#ifndef DMA_INTERFACE_H_
#define DMA_INTERFACE_H_

#include "STD_TYPES.h"

/* =============== DMA Controller =============== */

typedef enum
{
    DMA_CONTROLLER_1 = 0,
    DMA_CONTROLLER_2

} DMA_Controller_t;


/* =============== DMA Streams =============== */

typedef enum
{
    DMA_STREAM_0 = 0,
    DMA_STREAM_1,
    DMA_STREAM_2,
    DMA_STREAM_3,
    DMA_STREAM_4,
    DMA_STREAM_5,
    DMA_STREAM_6,
    DMA_STREAM_7

} DMA_Stream_t;


/* =============== DMA Channels =============== */

typedef enum
{
    DMA_CHANNEL_0 = 0,
    DMA_CHANNEL_1,
    DMA_CHANNEL_2,
    DMA_CHANNEL_3,
    DMA_CHANNEL_4,
    DMA_CHANNEL_5,
    DMA_CHANNEL_6,
    DMA_CHANNEL_7

} DMA_Channel_t;


/* =============== Transfer Direction =============== */

typedef enum
{
    DMA_PERIPHERAL_TO_MEMORY = 0,
    DMA_MEMORY_TO_PERIPHERAL = 1,
    DMA_MEMORY_TO_MEMORY     = 2

} DMA_Direction_t;


/* =============== Data Size =============== */

typedef enum
{
    DMA_BYTE      = 0,
    DMA_HALF_WORD = 1,
    DMA_WORD      = 2

} DMA_DataSize_t;


/* =============== Increment Mode =============== */

typedef enum
{
    DMA_INCREMENT_DISABLE = 0,
    DMA_INCREMENT_ENABLE  = 1

} DMA_Increment_t;


/* =============== Priority Level =============== */

typedef enum
{
    DMA_PRIORITY_LOW = 0,
    DMA_PRIORITY_MEDIUM,
    DMA_PRIORITY_HIGH,
    DMA_PRIORITY_VERY_HIGH

} DMA_Priority_t;


/* =============== Transfer Mode =============== */

typedef enum
{
    DMA_NORMAL_MODE   = 0,
    DMA_CIRCULAR_MODE = 1

} DMA_Mode_t;


/* =============== DMA Events =============== */

typedef enum
{
    DMA_EVENT_TRANSFER_COMPLETE = 0,
    DMA_EVENT_TRANSFER_ERROR,
    DMA_EVENT_DIRECT_MODE_ERROR

} DMA_Event_t;


/* =============== Callback Type =============== */

typedef void (*DMA_Callback_t)(DMA_Event_t);


/* =============== DMA Configuration =============== */

typedef struct
{
    DMA_Stream_t      Stream;
    DMA_Channel_t     Channel;
    DMA_Direction_t   Direction;

    DMA_DataSize_t    PeripheralSize;
    DMA_DataSize_t    MemorySize;

    DMA_Increment_t   PeripheralIncrement;
    DMA_Increment_t   MemoryIncrement;

    DMA_Priority_t    Priority;
    DMA_Mode_t        Mode;

    u32 PeripheralAddress;
    u32 MemoryAddress;

    u16 DataCount;

} DMA_Config_t;


/* =============== Public APIs =============== */

Std_ReturnType Mcal_DMA_Configure(
    DMA_Controller_t Copy_enuDMA,
    const DMA_Config_t *Copy_pstrConfig
);


Std_ReturnType Mcal_DMA_SetCallback(
    DMA_Controller_t Copy_enuDMA,
    DMA_Stream_t Copy_enuStream,
    DMA_Callback_t Copy_pfCallback
);


Std_ReturnType Mcal_DMA_Enable(
    DMA_Controller_t Copy_enuDMA,
    DMA_Stream_t Copy_enuStream
);


Std_ReturnType Mcal_DMA_Disable(
    DMA_Controller_t Copy_enuDMA,
    DMA_Stream_t Copy_enuStream
);


#endif /* DMA_INTERFACE_H_ */
