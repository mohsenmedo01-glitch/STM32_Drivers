#include "MCAL/GPIO/Interface.h"
#include "MCAL/RCC/RCC_Interface.h"
#include "MCAL/RCC/RCC_Private.h"
#include "BIT_MATH.h"
#include "STD_TYPES.h"
#include "MCAL/USART/Private.h"
#include "MCAL/USART/Interface.h"
#include "MCAL/DMA/DMA_Interface.h"
#include "MCAL/DMA/DMA_Private.h"


Std_ReturnType Mcal_DMA_Configure( DMA_Controller_t Copy_enuDMA, const DMA_Config_t *Copy_pstrConfig)
{
    Std_ReturnType Local_status = C_NOT_OK;

    DMA_tstrRegisters *Current_Stream = NULL;

    DMA_Stream_tstrRegisters *Local_pstrStream = NULL;

    u8 Local_u8FlagShift = 0U;

    const u8 Local_au8FlagShift[4] =
    {
        0U, 6U, 16U, 22U
    };


    /* # Check Configuration */

    if (Copy_pstrConfig == NULL)
    {
        return C_NOT_OK;
    }
    /* # Check Supported Direction */

    if ((Copy_pstrConfig->Direction == DMA_PERIPHERAL_TO_MEMORY) &&(Copy_pstrConfig->Direction == DMA_MEMORY_TO_PERIPHERAL))
    {
        return C_NOT_OK;
    }

    /* # Check Direct Mode Data Size */

    if (((u32)Copy_pstrConfig->PeripheralSize > DMA_WORD) || (Copy_pstrConfig->PeripheralSize != Copy_pstrConfig->MemorySize))
    {
        return C_NOT_OK;
    }


    /* # Select DMA and Enable Clock */

    if (Copy_enuDMA == DMA_CONTROLLER_1)
    {
        Current_Stream = DMA1;

        Local_status = Mcal_Rcc_Peripheral_EN_Clock(
            RCC_AHB1_DMA1EN,
            RCC_AHB1
        );
    }
    else if (Copy_enuDMA == DMA_CONTROLLER_2)
    {
        Current_Stream = DMA2;

        Local_status = Mcal_Rcc_Peripheral_EN_Clock(
            RCC_AHB1_DMA2EN,
            RCC_AHB1
        );
    }


    if (Local_status == C_OK)
    {
        /* # Select Stream */

        Local_pstrStream = &Current_Stream->Stream[Copy_pstrConfig->Stream];


        /* # Check Stream State */

        if (GET_BIT(Local_pstrStream->DMA_SxCR, DMA_SxCR_EN))
        {
            return C_NOT_OK;
        }


        /* # Clear Previous Interrupt Flags */

        Local_u8FlagShift =
            Local_au8FlagShift[Copy_pstrConfig->Stream % 4U];

        if (Copy_pstrConfig->Stream < DMA_STREAM_4)
        {
            Current_Stream->DMA_LIFCR =
                DMA_FLAG_ALL << Local_u8FlagShift;
        }
        else
        {
            Current_Stream->DMA_HIFCR =
                DMA_FLAG_ALL << Local_u8FlagShift;
        }


        /* # Channel Selection */

        Local_pstrStream->DMA_SxCR |=(u32)Copy_pstrConfig->Channel << DMA_SxCR_CHSEL_POS & DMA_SxCR_CHSEL_MASK;


        /* # Transfer Direction */

        if (Copy_pstrConfig->Direction == DMA_MEMORY_TO_PERIPHERAL)
        {
            SET_BIT(Local_pstrStream->DMA_SxCR, DMA_SxCR_DIR_POS);
        }
        else
        {
            CLR_BIT(Local_pstrStream->DMA_SxCR, DMA_SxCR_DIR_POS);
        }


        /* # Peripheral Data Size */


       if (Copy_pstrConfig->PeripheralSize == DMA_BYTE){
           CLR_BIT(Local_pstrStream->DMA_SxCR, 11U);
           CLR_BIT(Local_pstrStream->DMA_SxCR, 12U);
       }
       else if (Copy_pstrConfig->PeripheralSize == DMA_HALF_WORD){
           SET_BIT(Local_pstrStream->DMA_SxCR, 11U);
           CLR_BIT(Local_pstrStream->DMA_SxCR, 12U);
       }
       else if (Copy_pstrConfig->PeripheralSize == DMA_WORD){
           CLR_BIT(Local_pstrStream->DMA_SxCR, 11U);
           SET_BIT(Local_pstrStream->DMA_SxCR, 12U);
           }
       else{
        return C_NOT_OK;
       }
        
       
                 /* # Memory Data Size */

       if (Copy_pstrConfig->PeripheralSize == DMA_BYTE){
           CLR_BIT(Local_pstrStream->DMA_SxCR, 13U);
           CLR_BIT(Local_pstrStream->DMA_SxCR, 14U);
       }
       else if (Copy_pstrConfig->PeripheralSize == DMA_HALF_WORD){
           SET_BIT(Local_pstrStream->DMA_SxCR, 13U);
           CLR_BIT(Local_pstrStream->DMA_SxCR, 14U);
       }
       else if (Copy_pstrConfig->PeripheralSize == DMA_WORD){
           CLR_BIT(Local_pstrStream->DMA_SxCR, 13U);
           SET_BIT(Local_pstrStream->DMA_SxCR, 14U);
           }
       else{
        return C_NOT_OK;
       }


        

        /* # Peripheral Increment */

        if (Copy_pstrConfig->PeripheralIncrement ==DMA_INCREMENT_ENABLE)
        {
            SET_BIT(Local_pstrStream->DMA_SxCR, DMA_SxCR_PINC);
        }
        else
        {
            CLR_BIT(Local_pstrStream->DMA_SxCR, DMA_SxCR_PINC);
        }


        /* # Memory Increment */

        if (Copy_pstrConfig->MemoryIncrement == DMA_INCREMENT_ENABLE)
        {
            SET_BIT(Local_pstrStream->DMA_SxCR, DMA_SxCR_MINC);
        }
        else
        {
            CLR_BIT(Local_pstrStream->DMA_SxCR, DMA_SxCR_MINC);
        }


               /* # Priority Level */
        
        
        if (Copy_pstrConfig->Priority == DMA_PRIORITY_LOW)
        {
            CLR_BIT(Local_pstrStream->DMA_SxCR, 16U);
            CLR_BIT(Local_pstrStream->DMA_SxCR, 17U);
        }
        else if (Copy_pstrConfig->Priority == DMA_PRIORITY_MEDIUM)
        {
            SET_BIT(Local_pstrStream->DMA_SxCR, 16U);
            CLR_BIT(Local_pstrStream->DMA_SxCR, 17U);
        }
        else if (Copy_pstrConfig->Priority == DMA_PRIORITY_HIGH)
        {
            CLR_BIT(Local_pstrStream->DMA_SxCR, 16U);
            SET_BIT(Local_pstrStream->DMA_SxCR, 17U);
        }
        else if (Copy_pstrConfig->Priority == DMA_PRIORITY_VERY_HIGH)
        {
            SET_BIT(Local_pstrStream->DMA_SxCR, 16U);
            SET_BIT(Local_pstrStream->DMA_SxCR, 17U);
        }
        else
        {
            return C_NOT_OK;
        }

        /* # Transfer Mode */

        if (Copy_pstrConfig->Mode == DMA_CIRCULAR_MODE)
        {
            SET_BIT(Local_pstrStream->DMA_SxCR, DMA_SxCR_CIRC);
        }
        else // DMA_NORMAL_MODE
        {
            CLR_BIT(Local_pstrStream->DMA_SxCR, DMA_SxCR_CIRC);
        }


        /* # Peripheral Address */

        Local_pstrStream->DMA_SxPAR =
            Copy_pstrConfig->PeripheralAddress;


        /* # Memory Address */

        Local_pstrStream->DMA_SxM0AR =
            Copy_pstrConfig->MemoryAddress;


        /* # Number of Data Items */

        Local_pstrStream->DMA_SxNDTR =
            Copy_pstrConfig->DataCount;


        /* # Direct Mode */

        Local_pstrStream->DMA_SxFCR = 0U;


        /* # Enable Interrupt Sources */
        
        SET_BIT(Local_pstrStream->DMA_SxCR, DMA_SxCR_TCIE); // Send interrupt when dma finish transilation
        SET_BIT(Local_pstrStream->DMA_SxCR, DMA_SxCR_TEIE);   //transfer error interrup
        SET_BIT(Local_pstrStream->DMA_SxCR, DMA_SxCR_DMEIE);  // Direct mode error interrupt


        Local_status = C_OK;
    }

    return Local_status;
}



Std_ReturnType Mcal_DMA_Enable( DMA_Controller_t Copy_enuDMA, DMA_Stream_t Copy_enuStream)
{
    Std_ReturnType Local_status = C_NOT_OK;

    DMA_tstrRegisters *Local_pstrDMA = NULL;

    DMA_Stream_tstrRegisters *Local_pstrStream = NULL;


    /* # Select DMA Controller */

    if (Copy_enuDMA == DMA_CONTROLLER_1)
    {
        Local_pstrDMA = DMA1;
    }
    else if (Copy_enuDMA == DMA_CONTROLLER_2)
    {
        Local_pstrDMA = DMA2;
    }
    else
    {
        return C_NOT_OK;
    }

    /* # Select Stream */

    Local_pstrStream = &Local_pstrDMA->Stream[Copy_enuStream]; // Local_pstrStream = &DMA2->Stream[7];

    /* # Enable DMA Stream */

    SET_BIT(Local_pstrStream->DMA_SxCR, DMA_SxCR_EN);

    Local_status = C_OK;

    return Local_status;
}


Std_ReturnType Mcal_DMA_Disable( DMA_Controller_t Copy_enuDMA, DMA_Stream_t Copy_enuStream)
{
    Std_ReturnType Local_status = C_NOT_OK;

    DMA_tstrRegisters *Local_pstrDMA = NULL;

    DMA_Stream_tstrRegisters *Local_pstrStream = NULL;


    /* # Select DMA Controller */

    if (Copy_enuDMA == DMA_CONTROLLER_1)
    {
        Local_pstrDMA = DMA1;
    }
    else if (Copy_enuDMA == DMA_CONTROLLER_2)
    {
        Local_pstrDMA = DMA2;
    }
    else
    {
        return C_NOT_OK;
    }

    /* # Select Stream */

    Local_pstrStream = &Local_pstrDMA->Stream[Copy_enuStream]; // Local_pstrStream = &DMA2->Stream[7];

    /* # Enable DMA Stream */

    CLR_BIT(Local_pstrStream->DMA_SxCR, DMA_SxCR_EN);

    while (GET_BIT(Local_pstrStream->DMA_SxCR, DMA_SxCR_EN))
    {
    /* Wait */
    }

    Local_status = C_OK;

    return Local_status;
}


static DMA_Callback_t DMA_Callbacks[2][8] = {0};

Std_ReturnType Mcal_DMA_SetCallback(
    DMA_Controller_t Copy_enuDMA,
    DMA_Stream_t Copy_enuStream,
    DMA_Callback_t Copy_pfCallback)
{
    Std_ReturnType Local_status = C_NOT_OK;

    /* # Check Callback Address */

    if (Copy_pfCallback == NULL)
    {
        return C_NOT_OK;
    }


    /* # Store Callback Address */

    DMA_Callbacks[Copy_enuDMA][Copy_enuStream] =
        Copy_pfCallback;


    Local_status = C_OK;

    return Local_status;
}