
#ifndef HSWITCH_INTERFACE_H_
#define HSWITCH_INTERFACE_H_

#include "STD_TYPES.h"
typedef enum
{
    HSWITCH_RELEASED = 0,
    HSWITCH_PRESSED = 1

} HSwitch_State_t;

typedef enum
{
    HSWITCH_0 = 0,
    HSWITCH_1,
    HSWITCH_2,

    HSWITCH_COUNT

} HSwitch_t;


Std_ReturnType Hal_HSwitch_Init(void);
Std_ReturnType Hal_HSwitch_Runnable(void);
Std_ReturnType Hal_HSwitch_ReadState(u8 *State);
#endif