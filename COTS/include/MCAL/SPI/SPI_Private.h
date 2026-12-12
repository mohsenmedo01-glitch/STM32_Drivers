
#ifndef SPI_PRIVATE_H_
#define SPI_PRIVATE_H_

#include "STD_TYPES.h"


/* ========================================= */
/*          SPI BASE ADDRESSES               */
/* ========================================= */

#define SPI1_BASE_ADDRESS    0x40013000UL


/* ========================================= */
/*          SPI REGISTERS                    */
/* ========================================= */

typedef struct
{
    volatile u32 SPI_CR1;
    volatile u32 SPI_CR2;
    volatile u32 SPI_SR;
    volatile u32 SPI_DR;
    volatile u32 SPI_CRCPR;
    volatile u32 SPI_RXCRCR;
    volatile u32 SPI_TXCRCR;
    volatile u32 SPI_I2SCFGR;
    volatile u32 SPI_I2SPR;

} SPI_tstrRegisters;


/* ========================================= */
/*          SPI PERIPHERAL POINTERS          */
/* ========================================= */

#define SPI1 ((SPI_tstrRegisters*)SPI1_BASE_ADDRESS)


/* ========================================= */
/*          SPI_CR1 BIT POSITIONS            */
/* ========================================= */

#define SPI_CR1_CPHA          0U
#define SPI_CR1_CPOL          1U
#define SPI_CR1_MSTR          2U

#define SPI_CR1_BR0           3U
#define SPI_CR1_BR1           4U
#define SPI_CR1_BR2           5U

#define SPI_CR1_SPE           6U
#define SPI_CR1_LSBFIRST      7U
#define SPI_CR1_SSI           8U
#define SPI_CR1_SSM           9U
#define SPI_CR1_RXONLY        10U
#define SPI_CR1_DFF           11U
#define SPI_CR1_CRCEN         13U
#define SPI_CR1_BIDIMODE      15U


/* ========================================= */
/*          SPI_CR1 FIELD MASKS              */
/* ========================================= */

#define SPI_CR1_BR_POS        3U
#define SPI_CR1_BR_MASK       (0x7UL << SPI_CR1_BR_POS)


/* ========================================= */
/*          SPI_CR2 BIT POSITIONS            */
/* ========================================= */

#define SPI_CR2_SSOE          2U
#define SPI_CR2_FRF           3U
#define SPI_CR2_ERRIE         5U
#define SPI_CR2_RXNEIE        6U
#define SPI_CR2_TXEIE         7U


/* ========================================= */
/*          SPI_SR BIT POSITIONS             */
/* ========================================= */

#define SPI_SR_RXNE           0U
#define SPI_SR_TXE            1U
#define SPI_SR_MODF           5U
#define SPI_SR_OVR            6U
#define SPI_SR_BSY            7U


/* ========================================= */
/*          SPI_I2SCFGR BIT POSITIONS        */
/* ========================================= */

#define SPI_I2SCFGR_I2SMOD    11U


#endif
