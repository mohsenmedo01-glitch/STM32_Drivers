
#ifndef SPI_INTERFACE_H_
#define SPI_INTERFACE_H_

#include "STD_TYPES.h"


/* =============== Master / Slave =============== */

typedef enum
{
    SPI_SLAVE  = 0,
    SPI_MASTER = 1

} SPI_Mode_t;


/* =============== Clock Polarity =============== */

typedef enum
{
    SPI_CPOL_LOW  = 0,
    SPI_CPOL_HIGH = 1

} SPI_ClockPolarity_t;


/* =============== Clock Phase =============== */

typedef enum
{
    SPI_CPHA_FIRST_EDGE  = 0,
    SPI_CPHA_SECOND_EDGE = 1

} SPI_ClockPhase_t;


/* =============== Baud Rate =============== */

typedef enum
{
    SPI_PRESCALER_2   = 0,
    SPI_PRESCALER_4   = 1,
    SPI_PRESCALER_8   = 2,
    SPI_PRESCALER_16  = 3,
    SPI_PRESCALER_32  = 4,
    SPI_PRESCALER_64  = 5,
    SPI_PRESCALER_128 = 6,
    SPI_PRESCALER_256 = 7

} SPI_BaudRate_t;


/* =============== Data Frame =============== */

typedef enum
{
    SPI_DATA_8_BITS  = 0,
    SPI_DATA_16_BITS = 1

} SPI_DataBits_t;


/* =============== Bit Order =============== */

typedef enum
{
    SPI_MSB_FIRST = 0,
    SPI_LSB_FIRST = 1

} SPI_BitOrder_t;


/* =============== SPI Configuration =============== */

typedef struct
{
    SPI_Mode_t Mode;
    SPI_ClockPolarity_t ClockPolarity;
    SPI_ClockPhase_t ClockPhase;
    SPI_BaudRate_t BaudRate;
    SPI_DataBits_t DataBits;
    SPI_BitOrder_t BitOrder;

} SPI_Config_t;


/* =============== Function Prototypes =============== */

Std_ReturnType Mcal_SPI1_enuGPIOConfig(
    SPI_Mode_t Copy_enuMode
);

Std_ReturnType Mcal_SPI1_Init(
    const SPI_Config_t *Copy_pstrConfig
);

void SPI1_Enable(void);

void SPI1_Disable(void);


/* Master only: control the external CS GPIO */

void Mcal_SPI1_SelectSlave(void);

void Mcal_SPI1_DeselectSlave(void);


/* Exchange one frame */

Std_ReturnType Mcal_SPI1_TransmitReceive(
    u16 Copy_u16TxData,
    u16 *Copy_pu16RxData
);


#endif
