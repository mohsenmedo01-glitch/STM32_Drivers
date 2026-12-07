
#ifndef NVIC_PRIVATE_H_
#define NVIC_PRIVATE_H_

#include "STD_TYPES.h"

/* ========== NVIC Base Address ========== */

#define NVIC_BASE_ADDRESS  0xE000E100UL

/* ========== NVIC Registers Structure ========== */

typedef struct
{
    volatile u32 ISER[8];
    u32 RESERVED0[24];

    volatile u32 ICER[8];
    u32 RESERVED1[24];

    volatile u32 ISPR[8];
    u32 RESERVED2[24];

    volatile u32 ICPR[8];
    u32 RESERVED3[24];

    volatile u32 IABR[8];
    u32 RESERVED4[56];

    volatile u32 IPR[60];
    u32 RESERVED5[644];

    volatile u32 STIR;

} NVIC_tstrRegisters;

/* ========== NVIC Peripheral Pointer ========== */

#define NVIC ((volatile NVIC_tstrRegisters *)NVIC_BASE_ADDRESS)

/* ========== SCB Registers ========== */

#define SCB_AIRCR (*(volatile u32 *)0xE000ED0CUL)


#define AIRCR_PRIGROUP_POS    8U
#define AIRCR_PRIGROUP_MASK   (0x7UL << AIRCR_PRIGROUP_POS)

#define AIRCR_VECTKEY_POS     16U
#define AIRCR_VECTKEY        0x5FAUL


/* Priority Configuration */

#define NVIC_PRIORITY_BITS   4U
#define NVIC_PRIORITY_SHIFT  4U

#endif /* NVIC_PRIVATE_H_ */
