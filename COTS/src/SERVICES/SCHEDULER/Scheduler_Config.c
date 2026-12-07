#include "SERVICES/SCHEDULER/Scheduler_Config.h"
#include "MCAL/GPIO/Interface.h"

static void LED_ON(void)
{
    (void)Mcal_GPIO_enuSetPinValue(
        GPIO_C, GPIO_PIN_14, GPIO_HIGH
    );
}

static void LED_OFF(void)
{
    (void)Mcal_GPIO_enuSetPinValue(
        GPIO_C, GPIO_PIN_14, GPIO_LOW
    );
}

const Sched_Runnable_t Sched_Runnables_arr[SCHED_MAX_RUNNABLES] =
{
    /* Function, Period, Priority, First delay */
    {LED_ON,  1000U, 0U,   0U},
    {LED_OFF, 1000U, 0U, 500U}
};