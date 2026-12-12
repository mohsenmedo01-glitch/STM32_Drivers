#include "STD_TYPES.h"
#include "BIT_MATH.h"
#include "MCAL/GPIO/Interface.h"
#include "MCAL/GPIO/Private.h"
#include "MCAL/RCC/RCC_Interface.h"
#include "MCAL/NVIC/NVIC_Interface.h"
#include "MCAL/SPI/SPI_Private.h"
#include "MCAL/SPI/SPI_Interface.h"

/* ================= MACROS ================= */
#define SPI1_AF                 5U
#define SPI1_RCC_ENABLE_BIT     12U
#define SPI1_CS_PIN             GPIO_PIN_4

/* ================= VARIABLES ================= */
static u16 SPI1_TxData = 0U;
static u16 *SPI1_RxPtr = NULL;
static volatile u8 SPI1_Busy = 0U;
static void (*SPI1_CallBack)(Std_ReturnType) = NULL;

/* ================= GPIO CONFIG ================= */
Std_ReturnType Mcal_SPI1_enuGPIOConfig(SPI_Mode_t Copy_enuMode)
{
    Std_ReturnType Local_status = C_NOT_OK;
    u8 Local_Pin;

    if (Copy_enuMode != SPI_MASTER && Copy_enuMode != SPI_SLAVE)
    {
        return C_NOT_OK;
    }

    Local_status = Mcal_Rcc_Peripheral_EN_Clock(RCC_AHB1_GPIOAEN, RCC_AHB1);

    /* PA5 = SCK, PA6 = MISO, PA7 = MOSI */
    for (Local_Pin = GPIO_PIN_5;
         Local_Pin <= GPIO_PIN_7 && Local_status == C_OK;
         Local_Pin++)
    {
        Local_status = Mcal_GPIO_enuPinOutType(GPIO_A, Local_Pin, GPIO_PUSH_PULL);
        if (Local_status == C_OK)
        {
            Local_status = Mcal_GPIO_enuSetAlternateFunction(GPIO_A, Local_Pin, SPI1_AF);
        }
        if (Local_status == C_OK)
        {
            Local_status = Mcal_GPIO_enuPinMode(GPIO_A, Local_Pin, Alternate_function_mode);
        }
    }

    if (Local_status == C_OK)
    {
        if (Copy_enuMode == SPI_MASTER)
        {
            /* Preload HIGH before switching PA4 to output. */
            GPIOA->GPIO_BSRR = (1UL << SPI1_CS_PIN);
            Local_status = Mcal_GPIO_enuSetPinValue(GPIO_A, SPI1_CS_PIN, GPIO_HIGH);
        }
        else
        {
            Local_status = Mcal_GPIO_enuSetAlternateFunction(GPIO_A, SPI1_CS_PIN, SPI1_AF);
            if (Local_status == C_OK)
            {
                Local_status = Mcal_GPIO_enuPinMode(GPIO_A, SPI1_CS_PIN, Alternate_function_mode);
            }
        }
    }
    return Local_status;
}

/* ================= SPI INIT ================= */
Std_ReturnType Mcal_SPI1_Init(const SPI_Config_t *Copy_pstrConfig)
{
    Std_ReturnType Local_status;

    // if (Copy_pstrConfig == NULL || SPI1_Busy != 0U)
    // {
    //     return C_NOT_OK;
    // }
    // if ((u32)Copy_pstrConfig->Mode > 1U ||
    //     (u32)Copy_pstrConfig->ClockPolarity > 1U ||
    //     (u32)Copy_pstrConfig->ClockPhase > 1U ||
    //     (u32)Copy_pstrConfig->BaudRate > 7U ||
    //     (u32)Copy_pstrConfig->DataBits > 1U ||
    //     (u32)Copy_pstrConfig->BitOrder > 1U)
    // {
    //     return C_NOT_OK;
    // }

    // enable clock for spi

    Local_status = Mcal_Rcc_Peripheral_EN_Clock(SPI1_RCC_ENABLE_BIT, RCC_APB2);
    if (Local_status != C_OK) return Local_status;


    /* Init requires an idle peripheral and no pending transfer. */
    // check if spi is enable or busy 
    if (GET_BIT(SPI1->SPI_CR1, SPI_CR1_SPE) || GET_BIT(SPI1->SPI_SR, SPI_SR_BSY)) return C_NOT_OK;

    Local_status = Mcal_SPI1_enuGPIOConfig(Copy_pstrConfig->Mode);
    if (Local_status != C_OK) return Local_status;

    // to stop I2C
    CLR_BIT(SPI1->SPI_I2SCFGR, SPI_I2SCFGR_I2SMOD);
    SPI1->SPI_CR1 = 0U;
    SPI1->SPI_CR2 = 0U;

    /* # Master / Slave and NSS */
    if (Copy_pstrConfig->Mode == SPI_MASTER)
    {
        SET_BIT(SPI1->SPI_CR1, SPI_CR1_MSTR);
        SET_BIT(SPI1->SPI_CR1, SPI_CR1_SSM);
        SET_BIT(SPI1->SPI_CR1, SPI_CR1_SSI);
    }
            /* # CPOL */
    if (Copy_pstrConfig->ClockPolarity == SPI_CPOL_HIGH)
        SET_BIT(SPI1->SPI_CR1, SPI_CR1_CPOL);
             /* # CPHA */
    if (Copy_pstrConfig->ClockPhase == SPI_CPHA_SECOND_EDGE)
        SET_BIT(SPI1->SPI_CR1, SPI_CR1_CPHA);
              /* # Data Frame */
    if (Copy_pstrConfig->DataBits == SPI_DATA_16_BITS)
        SET_BIT(SPI1->SPI_CR1, SPI_CR1_DFF);
              /* # Bit Order */
    if (Copy_pstrConfig->BitOrder == SPI_LSB_FIRST)
        SET_BIT(SPI1->SPI_CR1, SPI_CR1_LSBFIRST);
              /* # Baud Rate */
    SPI1->SPI_CR1 &= ~SPI_CR1_BR_MASK;
    SPI1->SPI_CR1 |= ((u32)Copy_pstrConfig->BaudRate << SPI_CR1_BR_POS);

    return Mcal_NVIC_EnableIRQ(NVIC_SPI1_IRQ);
}

/* ================= ENABLE / DISABLE ================= */
void SPI1_Enable(void)
{
    SET_BIT(SPI1->SPI_CR1, SPI_CR1_SPE);
}

void SPI1_Disable(void)
{
    if (SPI1_Busy == 0U && GET_BIT(SPI1->SPI_SR, SPI_SR_BSY) == 0U)
        CLR_BIT(SPI1->SPI_CR1, SPI_CR1_SPE);
}

/* ================= SLAVE SELECTION ================= */
void Mcal_SPI1_SelectSlave(void)
{
    if (GET_BIT(SPI1->SPI_CR1, SPI_CR1_MSTR) && SPI1_Busy == 0U)
        GPIOA->GPIO_BSRR = (1UL << (SPI1_CS_PIN + 16U));
}

void Mcal_SPI1_DeselectSlave(void)
{
    /* Master only: call from main after completion, not from IRQ. */
    if (SPI1_Busy == 0U)
    {
        while (GET_BIT(SPI1->SPI_SR, SPI_SR_TXE) == 0U) {}
        while (GET_BIT(SPI1->SPI_SR, SPI_SR_BSY) == 1U) {}
        GPIOA->GPIO_BSRR = (1UL << SPI1_CS_PIN);
    }
}

/* ================= CALLBACK ================= */
void Mcal_SPI1_SetCallBack(void (*Copy_pfCallBack)(Std_ReturnType))
{
    if (SPI1_Busy == 0U) SPI1_CallBack = Copy_pfCallBack;
}

u8 Mcal_SPI1_IsBusy(void)
{
    return SPI1_Busy;
}

/* ================= TRANSMIT RECEIVE IT ================= */
Std_ReturnType Mcal_SPI1_TransmitReceive_IT(u16 Copy_u16TxData,
                                           u16 *Copy_pu16RxData)
{
    if (Copy_pu16RxData == NULL || SPI1_Busy != 0U ||
        GET_BIT(SPI1->SPI_CR1, SPI_CR1_SPE) == 0U ||
        GET_BIT(SPI1->SPI_SR, SPI_SR_TXE) == 0U ||
        GET_BIT(SPI1->SPI_SR, SPI_SR_RXNE) ||
        GET_BIT(SPI1->SPI_SR, SPI_SR_OVR) ||
        GET_BIT(SPI1->SPI_SR, SPI_SR_MODF))
    {
        return C_NOT_OK;
    }

    SPI1_TxData = Copy_u16TxData;
    SPI1_RxPtr = Copy_pu16RxData;
    SPI1_Busy = 1U;

    SET_BIT(SPI1->SPI_CR2, SPI_CR2_ERRIE);
    SET_BIT(SPI1->SPI_CR2, SPI_CR2_RXNEIE);

    if (GET_BIT(SPI1->SPI_CR1, SPI_CR1_MSTR))
    {
        /* Master starts the transfer from TXE interrupt. */
        SET_BIT(SPI1->SPI_CR2, SPI_CR2_TXEIE);
    }
    else
    {
        /* Slave preloads DR before master asserts CS / starts SCK. */
        SPI1->SPI_DR = GET_BIT(SPI1->SPI_CR1, SPI_CR1_DFF) ?
                       SPI1_TxData : (u8)SPI1_TxData;
    }
    return C_OK;
}

/* ================= SPI IRQ CALLBACK ================= */
void SPI1_IRQ_Callback(void)
{
    u32 Local_SR = SPI1->SPI_SR;
    u16 Local_RxData;

    /* # Handle errors first */
    // if (GET_BIT(SPI1->SPI_CR2, SPI_CR2_ERRIE) &&
    //     (GET_BIT(Local_SR, SPI_SR_OVR) || GET_BIT(Local_SR, SPI_SR_MODF)))
    // {
    //     CLR_BIT(SPI1->SPI_CR2, SPI_CR2_TXEIE);
    //     CLR_BIT(SPI1->SPI_CR2, SPI_CR2_RXNEIE);
    //     CLR_BIT(SPI1->SPI_CR2, SPI_CR2_ERRIE);
    //     if (GET_BIT(Local_SR, SPI_SR_OVR))
    //     {
    //         (void)SPI1->SPI_DR;
    //         (void)SPI1->SPI_SR;
    //     }
    //     if (GET_BIT(Local_SR, SPI_SR_MODF))
    //     {
    //         (void)SPI1->SPI_SR;
    //         CLR_BIT(SPI1->SPI_CR1, SPI_CR1_SPE);
    //     }
    //     SPI1_RxPtr = NULL;
    //     SPI1_Busy = 0U;
    //     if (SPI1_CallBack != NULL) SPI1_CallBack(C_NOT_OK);
    //     return;
    // }

    /* # TXE: Send one frame */
    if (GET_BIT(SPI1->SPI_SR, SPI_SR_TXE) &&
        GET_BIT(SPI1->SPI_CR2, SPI_CR2_TXEIE))
    {
        SPI1->SPI_DR = GET_BIT(SPI1->SPI_CR1, SPI_CR1_DFF) ?
                       SPI1_TxData : (u8)SPI1_TxData;
        CLR_BIT(SPI1->SPI_CR2, SPI_CR2_TXEIE);
    }

    /* # RXNE: Receive one frame */
    if (GET_BIT(SPI1->SPI_SR, SPI_SR_RXNE) &&
        GET_BIT(SPI1->SPI_CR2, SPI_CR2_RXNEIE))
    {
        Local_RxData = (u16)SPI1->SPI_DR;
        if (SPI1_RxPtr != NULL)
        {
            *SPI1_RxPtr = GET_BIT(SPI1->SPI_CR1, SPI_CR1_DFF) ?
                          Local_RxData : (u8)Local_RxData;
        }
        CLR_BIT(SPI1->SPI_CR2, SPI_CR2_RXNEIE);
        CLR_BIT(SPI1->SPI_CR2, SPI_CR2_ERRIE);
        SPI1_RxPtr = NULL;
        SPI1_Busy = 0U;
        if (SPI1_CallBack != NULL) SPI1_CallBack(C_OK);
    }
}

void SPI1_IRQHandler(void)
{
    SPI1_IRQ_Callback();
}
