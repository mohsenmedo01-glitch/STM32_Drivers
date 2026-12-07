
#ifndef DMA_PRIVATE_H_
#define DMA_PRIVATE_H_

#include "STD_TYPES.h"

/* ========================================= */
/*          DMA BASE ADDRESSES               */
/* ========================================= */

#define DMA1_BASE_ADDRESS  0x40026000UL
#define DMA2_BASE_ADDRESS  0x40026400UL

#define DMA_STREAM_COUNT   8U


/* ========================================= */
/*          DMA STREAM REGISTERS             */
/* ========================================= */

/*

-->          we have 8 streams

-->          each stream has 6 register

*/ 



typedef struct
{
    volatile u32 DMA_SxCR;    //Configuration
    volatile u32 DMA_SxNDTR;  //Data Counter
    volatile u32 DMA_SxPAR;   //Peripheral Address
    volatile u32 DMA_SxM0AR;  //Memory Address
    volatile u32 DMA_SxM1AR;  //second Memory Address
    volatile u32 DMA_SxFCR;   //FIFO Control

} DMA_Stream_tstrRegisters;


/* ========================================= */
/*          DMA CONTROLLER REGISTERS         */
/* ========================================= */

typedef struct
{
    volatile u32 DMA_LISR;
    volatile u32 DMA_HISR;
    volatile u32 DMA_LIFCR;
    volatile u32 DMA_HIFCR;

    DMA_Stream_tstrRegisters Stream[DMA_STREAM_COUNT];

} DMA_tstrRegisters;


/* ========================================= */
/*          DMA PERIPHERAL POINTERS          */
/* ========================================= */

#define DMA1 ((DMA_tstrRegisters*)DMA1_BASE_ADDRESS)
#define DMA2 ((DMA_tstrRegisters*)DMA2_BASE_ADDRESS)


/* ========================================= */
/*          DMA_SxCR BIT POSITIONS           */
/* ========================================= */

#define DMA_SxCR_EN          0U
#define DMA_SxCR_DMEIE       1U
#define DMA_SxCR_TEIE        2U
#define DMA_SxCR_HTIE        3U
#define DMA_SxCR_TCIE        4U
#define DMA_SxCR_PFCTRL      5U

#define DMA_SxCR_DIR_POS     6U
#define DMA_SxCR_CIRC        8U
#define DMA_SxCR_PINC        9U
#define DMA_SxCR_MINC       10U

#define DMA_SxCR_PSIZE_POS  11U
#define DMA_SxCR_MSIZE_POS  13U
#define DMA_SxCR_PINCOS     15U
#define DMA_SxCR_PL_POS     16U
#define DMA_SxCR_DBM        18U
#define DMA_SxCR_CT         19U

#define DMA_SxCR_PBURST_POS 21U
#define DMA_SxCR_MBURST_POS 23U
#define DMA_SxCR_CHSEL_POS  25U


/* ========================================= */
/*          DMA_SxCR FIELD MASKS             */
/* ========================================= */

#define DMA_SxCR_DIR_MASK    (0x3UL << DMA_SxCR_DIR_POS)
#define DMA_SxCR_PSIZE_MASK  (0x3UL << DMA_SxCR_PSIZE_POS)
#define DMA_SxCR_MSIZE_MASK  (0x3UL << DMA_SxCR_MSIZE_POS)
#define DMA_SxCR_PL_MASK     (0x3UL << DMA_SxCR_PL_POS)
#define DMA_SxCR_PBURST_MASK (0x3UL << DMA_SxCR_PBURST_POS)
#define DMA_SxCR_MBURST_MASK (0x3UL << DMA_SxCR_MBURST_POS)
#define DMA_SxCR_CHSEL_MASK  (0x7UL << DMA_SxCR_CHSEL_POS)


/* ========================================= */
/*          DMA_SxFCR BIT POSITIONS          */
/* ========================================= */

#define DMA_SxFCR_DMDIS      2U
#define DMA_SxFCR_FEIE       7U


/* ========================================= */
/*          DMA INTERRUPT FLAG MASKS         */
/* ========================================= */

#define DMA_FLAG_FEIF       (1UL << 0U)
#define DMA_FLAG_DMEIF      (1UL << 2U)
#define DMA_FLAG_TEIF       (1UL << 3U)
#define DMA_FLAG_HTIF       (1UL << 4U)
#define DMA_FLAG_TCIF       (1UL << 5U)

#define DMA_FLAG_ALL        0x3DUL

#endif 
