                                    /*     author : Mohamed Junior          */
                                /*          Date 15/11/2026            */
#ifndef Scheduler_INTERFACE_H_
#define Scheduler_INTERFACE_H_

#include "STD_TYPES.h"

typedef struct
{
    void (*Runnable)(void);

    u32 CyclicTime;

    u8 Priority;

    u32 FirstDelay;

} Sched_Runnable_t;


Std_ReturnType Sched_Init(void);
void Sched_Start(void);


#endif