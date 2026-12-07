#include "MCAL/SYSTICK/SysTick_Interface.h"
#include "HAL/SWITCH/HSwitch_Config.h"
#include "HAL/SWITCH/HSwitch_Interface.h"
#include "HAL/SWITCH/HSwitch_Private.h"
#include "MCAL/RCC/RCC_Interface.h"
#include "MCAL/GPIO/Interface.h"
/* Private variables */

static u8 previous_reading = HSWITCH_RELEASED_LEVEL;
static GPIO_PinValue_t current_reading = GPIO_HIGH;
static u8 actual_status    = HSWITCH_RELEASED_LEVEL;
static u8 counter = 0U;

Std_ReturnType Hal_HSwitch_Init(void)
{
    Std_ReturnType status = C_NOT_OK;

    Mcal_Rcc_Peripheral_EN_Clock(RCC_AHB1_GPIOCEN, RCC_AHB1);

    status = Mcal_GPIO_enuPinMode( GPIO_C, GPIO_PIN_13, Input);

    if (status == C_OK)
    {
        previous_reading = HSWITCH_RELEASED_LEVEL;
        current_reading  = HSWITCH_RELEASED_LEVEL;
        actual_status    = HSWITCH_RELEASED_LEVEL;
        counter = 0U;
    }

    return status;
}
Std_ReturnType Hal_HSwitch_Runnable(void)
{
    Std_ReturnType status = C_NOT_OK;

    status = Mcal_GPIO_enuGetPinValue(
        GPIO_C,
        GPIO_PIN_13,
        &current_reading
    );

    if (status == C_OK)
    {
        /* Compare current and previous */
        if (current_reading == previous_reading)
        {
            if (counter < HSWITCH_DEBOUNCE_COUNT)
            {
                counter++;
            }
        }
        else
        {
            counter = 1U;
        }

        /* Save current reading */
        previous_reading = current_reading;

        /* Update stable state */
        if (counter >= HSWITCH_DEBOUNCE_COUNT)
        {
            actual_status = current_reading;
        }
    }

    return status;    
}

Std_ReturnType Hal_HSwitch_ReadState(u8 *State)
{
    Std_ReturnType status = C_NOT_OK;

    if (State != NULL)
    {
        if (actual_status == HSWITCH_PRESSED_LEVEL)
        {
            *State = HSWITCH_PRESSED;
        }
        else
        {
            *State = HSWITCH_RELEASED;
        }

        status = C_OK;
    }

    return status;
}
