#include "STD_TYPES.h"
#include "SERVICES/SCHEDULER/Scheduler_Interface.h"
#include "SERVICES/SCHEDULER/Scheduler_Config.h"
#include "MCAL/SYSTICK/SysTick_Interface.h"
// make array for counters ----- each runnable has own counter
static u32 Sched_counter_arr[SCHED_MAX_RUNNABLES];
static volatile u8 Sched_Ready_arr[SCHED_MAX_RUNNABLES];


Std_ReturnType Sched_Init(void){
    Std_ReturnType status = C_OK;
    u32 index_Runnable;
    // هلف على كل رنابل

    for(index_Runnable=0; index_Runnable<SCHED_MAX_RUNNABLES; index_Runnable++){

        // set the runnable counter ==  the first delay of the runnable
        // i will set only 2 first delay in 2 runnable counters--> because i have SCHED_MAX_RUNNABLES =2

        Sched_counter_arr[index_Runnable]=Sched_Runnables_arr[index_Runnable].FirstDelay;
        Sched_Ready_arr[index_Runnable] = 0;


        // if the first delay is 0 , i will mark the runnable as ready to run

        if (Sched_counter_arr[index_Runnable] == 0)
{
    Sched_Ready_arr[index_Runnable] = 1;

    Sched_counter_arr[index_Runnable] = Sched_Runnables_arr[index_Runnable].CyclicTime;
}
    }
    return status;
}



static void Sched_Tick(void)
{
    u32 index_counter;

    // we will go in the for  when the interrupt happens   

    for (index_counter = 0; index_counter < SCHED_MAX_RUNNABLES; index_counter++)
    {

        // i will go in the for 2 times only , means i will encrease thr counter for 2 runables only


        if (Sched_counter_arr[index_counter] > 0)
        {
            // Decrement the counter for the runnable
            Sched_counter_arr[index_counter]--; // if it is 500ms each for loop it will be 499 
        }

        // check if the counter has reached zero

        if (Sched_counter_arr[index_counter]==0){
            // means the runnable is ready to run

            Sched_Ready_arr[index_counter]=1; // mark the runnable as ready
            Sched_counter_arr[index_counter]=Sched_Runnables_arr[index_counter].CyclicTime; // set new counter value (CyclicTime)
        }
    }
}
static void Sched_Dispatch(void){
    u32 index_dispatch;

    for(index_dispatch=0; index_dispatch<SCHED_MAX_RUNNABLES;index_dispatch++) {

        if (Sched_Ready_arr[index_dispatch]==1){

            Sched_Ready_arr[index_dispatch]=0; // mark the runnable as not ready 
            Sched_Runnables_arr[index_dispatch].Runnable(); // call the runnable function
            

        }

    }
}
void Sched_Start(void){
    Mcal_SysTick_Init(AHB);
    Mcal_Set_CBF(Sched_Tick); // take the address of the function and run it in the interrupt handler in systick
    Mcal_Start_SysTick();


    while (1)
    {
        Sched_Dispatch();
    }

}