
#include "STD_TYPES.h"
#include "MCAL/NVIC/NVIC_Interface.h"
#include "MCAL/NVIC/NVIC_Private.h"

/* ========== Enable Interrupt ========== */

Std_ReturnType Mcal_NVIC_EnableIRQ(u8 Copy_u8IRQNumber)
{
    Std_ReturnType Local_enuErrorStatus = C_OK;

    if (Copy_u8IRQNumber <= 84U)
    {
        u8 Local_u8RegisterNumber = Copy_u8IRQNumber / 32U;
        u8 Local_u8BitNumber = Copy_u8IRQNumber % 32U;

        NVIC->ISER[Local_u8RegisterNumber] =(1UL << Local_u8BitNumber);
    }
    else
    {
        Local_enuErrorStatus = C_NOT_OK;
    }

    return Local_enuErrorStatus;
}

/* ========== Disable Interrupt ========== */

Std_ReturnType Mcal_NVIC_DisableIRQ(u8 Copy_u8IRQNumber)
{
    Std_ReturnType Local_enuErrorStatus = C_OK;

    if (Copy_u8IRQNumber <= 84U)
    {
        u8 Local_u8RegisterNumber = Copy_u8IRQNumber / 32U;
        u8 Local_u8BitNumber = Copy_u8IRQNumber % 32U;

        NVIC->ICER[Local_u8RegisterNumber] =(1UL << Local_u8BitNumber);
    }
    else
    {
        Local_enuErrorStatus = C_NOT_OK;
    }

    return Local_enuErrorStatus;
}

/* ========== Set Pending Interrupt ========== */

Std_ReturnType Mcal_NVIC_SetPendingIRQ(u8 Copy_u8IRQNumber)
{
    Std_ReturnType Local_enuErrorStatus = C_OK;

    if (Copy_u8IRQNumber <= 84U)
    {
        u8 Local_u8RegisterNumber = Copy_u8IRQNumber / 32U;
        u8 Local_u8BitNumber = Copy_u8IRQNumber % 32U;

        NVIC->ISPR[Local_u8RegisterNumber] =(1UL << Local_u8BitNumber);
    }
    else
    {
        Local_enuErrorStatus = C_NOT_OK;
    }

    return Local_enuErrorStatus;
}

/* ========== Clear Pending Interrupt ========== */
Std_ReturnType Mcal_NVIC_ClearPendingIRQ(u8 Copy_u8IRQNumber)

{
    Std_ReturnType Local_enuErrorStatus = C_OK;

    if (Copy_u8IRQNumber <= 84U)
    {
        u8 Local_u8RegisterNumber = Copy_u8IRQNumber / 32U;
        u8 Local_u8BitNumber = Copy_u8IRQNumber % 32U;

        NVIC->ICPR[Local_u8RegisterNumber] =(1UL << Local_u8BitNumber);
    }
    else
    {
        Local_enuErrorStatus = C_NOT_OK;
    }

    return Local_enuErrorStatus;
}
/* ========== Get Pending Interrupt ========== */
u32 Mcal_NVIC_GetPendingIRQ(u8 Copy_u8IRQNumber, u32 *Copy_pu32PendingStatus)
{
    u32 Local_u32PendingStatus = 0U;

    if (Copy_u8IRQNumber <= 84U)    // Make 84 const in config file , because i am too lasy
    {
        u8 Local_u8RegisterNumber = Copy_u8IRQNumber / 32U;

        u8 Local_u8BitNumber = Copy_u8IRQNumber % 32U;

        Local_u32PendingStatus =(NVIC->ISPR[Local_u8RegisterNumber]>> Local_u8BitNumber) & 1UL;
    }

    *Copy_pu32PendingStatus = Local_u32PendingStatus;
    return Local_u32PendingStatus;
}

Std_ReturnType Mcal_NVIC_SetPriority( NVIC_IRQ_t Copy_enuIRQ, NVIC_PriorityGrouping_t Copy_enuGrouping, u8 Copy_u8Group, u8 Copy_u8SubGroup
)
{
    Std_ReturnType Local_enuErrorStatus = C_OK;

    u8 Local_u8SubBits;
    u8 Local_u8Priority;
    u8 Local_u8RegisterNumber;
    u8 Local_u8ByteNumber;
    u8 Local_u8Shift;

    u32 Local_u32Reg;

    /* Step 1: Set Priority Grouping */

    Local_u32Reg = SCB_AIRCR;

    /* Keep only the configuration bits we need to preserve.
       Do not copy SYSRESETREQ back into AIRCR. */
    Local_u32Reg &= (1UL << 15U) | (1UL << 14U) | (1UL << 13U) | (1UL << 2U)  | (1UL << 1U);

    Local_u32Reg |= (0x5FAUL << 16U);

    Local_u32Reg |=
        ((u32)Copy_enuGrouping << 8U);

    SCB_AIRCR = Local_u32Reg;

    /* Step 2: Calculate Sub Bits */

    Local_u8SubBits = (u8)Copy_enuGrouping - 3U;

    /* Step 3: Encode Group and Subpriority */

    Local_u8Priority = (Copy_u8Group << Local_u8SubBits) | Copy_u8SubGroup;
    /* Step 4: Find the correct IPR Register */

    Local_u8RegisterNumber = (u8)Copy_enuIRQ / 4U;

    /* Step 5: Find the correct Byte */

    Local_u8ByteNumber = (u8)Copy_enuIRQ % 4U;

    /* Step 6: Find the bit position */

    Local_u8Shift =
        (Local_u8ByteNumber * 8U) + 4U;

    /* Step 7: Clear the old priority */

    NVIC->IPR[Local_u8RegisterNumber] &=
        ~(0xFUL << Local_u8Shift);

    /* Step 8: Write the new priority */

    NVIC->IPR[Local_u8RegisterNumber] |=
        ((u32)Local_u8Priority << Local_u8Shift);

    return Local_enuErrorStatus;
}

Std_ReturnType Mcal_NVIC_Set_SubPriority( NVIC_IRQ_t Copy_enuIRQ, u8 Copy_u8SubGroup)

{
    Std_ReturnType Local_enuErrorStatus = C_OK;

    u8 Local_u8RegisterNumber;
    u8 Local_u8ByteNumber;
    u8 Local_u8Shift;

    u32 Local_u32Reg;

    /* Step 1: Find the correct IPR Register */

    Local_u8RegisterNumber = (u8)Copy_enuIRQ / 4U;

    /* Step 2: Find the correct Byte */

    Local_u8ByteNumber = (u8)Copy_enuIRQ % 4U;

    /* Step 3: Find the bit position */

    Local_u8Shift = (Local_u8ByteNumber * 8U) + 4U;

    /* Step 4: Clear the old priority */

    NVIC->IPR[Local_u8RegisterNumber] &= ~(0xFUL << Local_u8Shift);

    /* Step 5: Write the new priority */

    NVIC->IPR[Local_u8RegisterNumber] |= ((u32)Copy_u8SubGroup << Local_u8Shift);

    return Local_enuErrorStatus;
}

