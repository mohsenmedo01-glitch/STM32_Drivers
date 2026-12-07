
#include "STD_TYPES.h"
#include "BIT_MATH.h"
#include "MCAL/SYSTICK/SysTick_Private.h"
#include "MCAL/SYSTICK/SysTick_Config.h"
#include "MCAL/SYSTICK/SysTick_Interface.h"
static void (*STK_CALLBACK)(void) = NULL;
static volatile u32 STK_ElapsedTicks = 0U;
static volatile u32 STK_RequiredTicks = 1U;
Std_ReturnType Mcal_SysTick_Init(RCC_CLK_TYPE_t copy_clk_type)
{
    Std_ReturnType Local_status = C_NOT_OK;

    /* Reset SysTick */
    Mcal_SysTick_Reset();

    /* Select Clock Source */
    Local_status = Mcal_SysTick_Clk(copy_clk_type);

    if (Local_status == C_OK)
    {
        /* Set Reload Value */
        if (copy_clk_type == AHB)
        {
            STK_LOAD = STK_LOAD_AHB;
        }
        else
        {
            STK_LOAD = STK_LOAD_AHB_8;
        }

        /* Clear Current Value */
        STK_VAL = 0U;      // optional, but recommended to clear the current value before starting the timer

        /* Enable SysTick */
        SET_BIT(STK_CTRL, STK_TICKINT); // Enable SysTick Interrupt
    }

    return Local_status;
}

Std_ReturnType Mcal_Start_SysTick(void)
{
    Std_ReturnType Local_status = C_NOT_OK;

    /* Enable SysTick */
    SET_BIT(STK_CTRL, STK_COUNTER_En_Dis);
    Local_status = C_OK;

    return Local_status;
}

Std_ReturnType Mcal_SysTick_Clk(RCC_CLK_TYPE_t copy_clk_type)
{
    Std_ReturnType Local_status = C_NOT_OK;

    switch (copy_clk_type)
    {
        case AHB_8:

            CLR_BIT(STK_CTRL, STK_CLKSOURCE);
            Local_status = C_OK;

            break;

        case AHB:

            SET_BIT(STK_CTRL, STK_CLKSOURCE);
            Local_status = C_OK;

            break;

        default:

            Local_status = C_NOT_OK;

            break;
    }

    return Local_status;
}

u32 Mcal_SysTick_Remain_count(void){

    return STK_VAL;
} 

Std_ReturnType Mcal_SysTick_Reset()
{
    Std_ReturnType Local_status = C_NOT_OK;
    CLR_BIT(STK_CTRL, STK_COUNTER_En_Dis );  // Make Counter disabled 
    CLR_BIT(STK_CTRL, STK_TICKINT);        // Disable SysTick Interrupt
    STK_VAL = RESET_COUNTER;      //= any value make the register =0 and reset the counter
    STK_LOAD=RESET_LOAD;
    Local_status=C_OK; 
    return Local_status;
}

Std_ReturnType Mcal_STK_Delay(u32 Copy_u32Delay_Seconds,RCC_CLK_TYPE_t copy_clk_type)
{
    Std_ReturnType Local_status = C_NOT_OK;

    u32 Local_u32RequiredOverflows;
    u32 Local_u32Counter;

    /* Convert Seconds to Milliseconds */
    Local_u32RequiredOverflows = Copy_u32Delay_Seconds * SECONDS;

    /* Reset SysTick */
    Mcal_SysTick_Reset();

    /* Select Clock Source */
    Local_status = Mcal_SysTick_Clk(copy_clk_type);

    if (Local_status == C_OK)
    {
        /* Set Reload Value */
        if (copy_clk_type == AHB)
        {
            STK_LOAD = STK_LOAD_AHB;
        }
        else
        {
            STK_LOAD = STK_LOAD_AHB_8;
        }

        /* Clear Current Value */
        STK_VAL = 0U;

        /* Enable SysTick */
        SET_BIT(STK_CTRL, STK_COUNTER_En_Dis);

        /* Wait for Required Overflows */
        for (Local_u32Counter = 0U;
            Local_u32Counter < Local_u32RequiredOverflows;
            Local_u32Counter++)
        {
            while (GET_BIT(STK_CTRL, STK_COUNTFLAG) == 0U)
            {
                /* Waiting for Overflow */
            }
        }

        /* Reset SysTick */
        Mcal_SysTick_Reset();
    }

    return Local_status;
}


Std_ReturnType Mcal_Set_CBF(void(*copy_FuncPtr)(void)){
    Std_ReturnType Local_status = C_NOT_OK;
    if(copy_FuncPtr!=NULL){
        STK_CALLBACK=copy_FuncPtr;
        Local_status=C_OK;
    }
    return Local_status;
}

Std_ReturnType Mcal_notify(u32 copy_seconds)
{
    Std_ReturnType Local_status = C_NOT_OK;

    STK_ElapsedTicks = 0U;
    STK_RequiredTicks = copy_seconds*SECONDS;
    Local_status = C_OK;

    return Local_status;
}


Std_ReturnType Mcal_notify_ms(u32 copy_seconds)
{
    Std_ReturnType Local_status = C_NOT_OK;

    STK_ElapsedTicks = 0U;
    STK_RequiredTicks = copy_seconds;
    Local_status = C_OK;

    return Local_status;
}

void SysTick_Handler(void){
    STK_ElapsedTicks++;

    if (STK_ElapsedTicks >= STK_RequiredTicks)
    {
        STK_ElapsedTicks = 0U;
        if(STK_CALLBACK!=NULL){
        STK_CALLBACK();
    }
    }
}