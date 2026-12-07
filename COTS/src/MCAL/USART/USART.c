#include "MCAL/GPIO/Interface.h"
#include "MCAL/RCC/RCC_Interface.h"
#include "MCAL/RCC/RCC_Private.h"
#include "BIT_MATH.h"
#include "STD_TYPES.h"
#include "MCAL/USART/Private.h"
#include "MCAL/USART/Interface.h"

/* ================= VARIABLES ================= */

static u8 USART1_TxData = 0U;
static volatile u8 USART1_TxBusy = 0U;

static u8 *USART1_RxPtr = NULL;
static volatile u8 USART1_RxBusy = 0U;


Std_ReturnType Mcal_USART1_enuGPIOConfig(void)
{
    Std_ReturnType Local_status = C_NOT_OK;

    /* # Enable GPIOA Clock */
    Local_status = Mcal_Rcc_Peripheral_EN_Clock(
        RCC_AHB1_GPIOAEN,
        RCC_AHB1
    );

    if (Local_status == C_OK)
    {
        /* # PA9 -> Alternate Function Mode */
        Local_status = Mcal_GPIO_enuPinMode(
            GPIO_A,
            GPIO_PIN_9,
            Alternate_function_mode
        );

        /* # PA10 -> Alternate Function Mode */
        if (Local_status == C_OK)
        {
            Local_status = Mcal_GPIO_enuPinMode(
                GPIO_A,
                GPIO_PIN_10,
                Alternate_function_mode
            );
        }

        /* # PA9 -> AF7 (USART1 TX) */
        if (Local_status == C_OK)
        {
            Local_status = Mcal_GPIO_enuSetAlternateFunction(
                GPIO_A,
                GPIO_PIN_9,
                7U
            );
        }

        /* # PA10 -> AF7 (USART1 RX) */
        if (Local_status == C_OK)
        {
            Local_status = Mcal_GPIO_enuSetAlternateFunction(
                GPIO_A,
                GPIO_PIN_10,
                7U
            );
        }
    }

    return Local_status;
}



/* ================= USART INIT ================= */

Std_ReturnType Mcal_USART_INTT(
    const USART_Config_t *Copy_pstrConfig)
{
    Std_ReturnType local_status = C_NOT_OK;

    u32 Local_USART_CLK = 0U;
    u32 Local_BaudDiv = 0U;
    u32 Local_Mantissa = 0U;
    u32 Local_Fraction = 0U;

    /* # Check Configuration */
    if (Copy_pstrConfig == NULL ||
        Copy_pstrConfig->BaudRate == 0U)
    {
        return C_NOT_OK;
    }

    /* # Enable USART1 Peripheral Clock */
local_status = Mcal_Rcc_Peripheral_EN_Clock( RCC_APB2_USART1EN, RCC_APB2 );

if (local_status == C_OK){

if (Copy_pstrConfig->Oversampling== USART_OVERSAMPLING_16){
        CLR_BIT(USART1->USART_CR1, OVER8);
        }    
        else{
            SET_BIT(USART1->USART_CR1, OVER8);
        }   
        
        if(Copy_pstrConfig->DataBits==USART_DATA_8_BITS){
            CLR_BIT(USART1->USART_CR1, USART_CR1_M);

        }
        else{
            SET_BIT(USART1->USART_CR1, USART_CR1_M);
        }

        if(Copy_pstrConfig->Parity==even){
            CLR_BIT(USART1->USART_CR1, USART_CR1_PS);

        }else if (Copy_pstrConfig->Parity==odd)
        {
            SET_BIT(USART1->USART_CR1, USART_CR1_PS);
        }
        else{
        CLR_BIT(USART1->USART_CR1, USART_CR1_PCE);
        }

        if(Copy_pstrConfig->Stop_Bit==stop_1){
            CLR_2BITS( USART1->USART_CR2, USART_CR2_STOP_POS, GPIO_MODER_MASK);
        }
        else if (Copy_pstrConfig->Stop_Bit==stop_05){
            SET_BIT(USART1->USART_CR2, 12U);

        }
        else
        {
            SET_BIT(USART1->USART_CR2, 13U);
        }
    
    
        local_status = Mcal_Rcc_GetPeripheralClock(
            RCC_APB2,
            &Local_USART_CLK
        );

        if ((local_status == C_OK) && (Copy_pstrConfig->BaudRate != 0U))
        {
            Local_BaudDiv = (Local_USART_CLK / (16 * Copy_pstrConfig->BaudRate ));
            u16 Local_Mantissa = Local_BaudDiv;
            Local_Fraction = Local_BaudDiv % 16U; 
            USART1->USART_BRR = (Local_Mantissa << 4U) | Local_Fraction;
        }
        else
        {
            local_status = C_NOT_OK;
        }
    }

    return local_status;
}   


/* ================= USART ENABLE ================= */

void USART1_Enable(void)
{
    /* # Enable Transmitter */
    SET_BIT(USART1->USART_CR1, USART_CR1_TE);

    /* # Enable Receiver */
    SET_BIT(USART1->USART_CR1, USART_CR1_RE);

    /* # Enable USART */
    SET_BIT(USART1->USART_CR1, USART_CR1_UE);
}


/* ================= TRANSMIT CHAR ================= */

Std_ReturnType Mcal_USART1_Transmit_IT(u8 Copy_u8Data)
{
    if (USART1_TxBusy == 1U)
    {
        return C_NOT_OK;
    }

    /* # Save Character */
    USART1_TxData = Copy_u8Data;

    /* # Mark Transmitter Busy */
    USART1_TxBusy = 1U;

    /* # Enable TXE Interrupt */
    SET_BIT(USART1->USART_CR1, USART_CR1_TXEIE);

    return C_OK;
}


/* ================= RECEIVE CHAR ================= */

Std_ReturnType Mcal_USART1_Receive_IT(u8 *Copy_pu8Data)
{
    if (Copy_pu8Data == NULL)
    {
        return C_NOT_OK;
    }

    if (USART1_RxBusy == 1U)
    {
        return C_NOT_OK;
    }

    /* # Save Destination Address */
    USART1_RxPtr = Copy_pu8Data;

    /* # Mark Receiver Busy */
    USART1_RxBusy = 1U;

    /* # Enable RXNE Interrupt */
    SET_BIT(USART1->USART_CR1, USART_CR1_RXNEIE);

    return C_OK;
}


/* ================= USART CALLBACK ================= */

void USART1_IRQ_Callback(void)
{
    /* # TXE: Send Character */
    if (GET_BIT(USART1->USART_SR, USART_SR_TXE) &&
        GET_BIT(USART1->USART_CR1, USART_CR1_TXEIE))
    {
        USART1->USART_DR = USART1_TxData;

        /* # Disable TXE Interrupt */
        CLR_BIT(USART1->USART_CR1, USART_CR1_TXEIE);

        /* # Enable TC Interrupt */
        SET_BIT(USART1->USART_CR1, USART_CR1_TCIE);
    }

    /* # RXNE: Receive Character */
    if (GET_BIT(USART1->USART_SR, USART_SR_RXNE) &&
        GET_BIT(USART1->USART_CR1, USART_CR1_RXNEIE))
    {
        *USART1_RxPtr = (u8)USART1->USART_DR;

        /* # Disable RXNE Interrupt */
        CLR_BIT(USART1->USART_CR1, USART_CR1_RXNEIE);

        /* # Receiver Is Free */
        USART1_RxBusy = 0U;
    }

    /* # TC: Transmission Complete */
    if (GET_BIT(USART1->USART_SR, USART_SR_TC) &&
        GET_BIT(USART1->USART_CR1, USART_CR1_TCIE))
    {
        /* # Disable TC Interrupt */
        CLR_BIT(USART1->USART_CR1, USART_CR1_TCIE);

        /* # Clear TC Flag */
        CLR_BIT(USART1->USART_SR, USART_SR_TC);

        /* # Transmitter Is Free */
        USART1_TxBusy = 0U;
    }
}


/* ================= USART IRQ HANDLER ================= */

void USART1_IRQHandler(void)
{
    USART1_IRQ_Callback();
}
