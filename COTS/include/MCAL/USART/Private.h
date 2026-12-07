
#ifndef USART_PRIVATE_H_
#define USART_PRIVATE_H_

#include "STD_TYPES.h"

/* USART1 Base Address */
#define USART1_BASE_ADDRESS  0x40011000UL

/* USART Register Structure */
typedef struct
{
    volatile u32 USART_SR;
    volatile u32 USART_DR;
    volatile u32 USART_BRR;
    volatile u32 USART_CR1;
    volatile u32 USART_CR2;
    volatile u32 USART_CR3;
    volatile u32 USART_GTPR;

} USART_tstrRegisters;

/* USART1 Peripheral Pointer */
#define USART1 ((USART_tstrRegisters*)USART1_BASE_ADDRESS)

/* USART_CR1 Bit Positions */
#define USART_CR1_UE       13U
#define USART_CR1_M        12U
#define USART_CR1_PCE      10U
#define USART_CR1_PS        9U
#define USART_CR1_TXEIE     7U
#define USART_CR1_TCIE      6U
#define USART_CR1_RXNEIE    5U
#define USART_CR1_TE        3U
#define USART_CR1_RE        2U
#define OVER8               15U

/* USART_SR Bit Positions */
#define USART_SR_TXE        7U
#define USART_SR_TC         6U
#define USART_SR_RXNE       5U
#define USART_SR_ORE        3U
#define USART_SR_NE         2U
#define USART_SR_FE         1U
#define USART_SR_PE         0U

/* USART_CR2 */
#define USART_CR2_STOP_POS  12U

/* USART_CR3 */
#define USART_CR3_DMAT      7U
#define USART_CR3_DMAR      6U

#endif
