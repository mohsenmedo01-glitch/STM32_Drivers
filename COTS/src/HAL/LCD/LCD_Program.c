#include "STD_TYPES.h"
#include "HAL/LCD/LCD_Interface.h"
#include "MCAL/GPIO/Interface.h"
#include "HAL/LCD/LCD_Config.h"


Std_ReturnType LCD_enuInit(void){
    Std_ReturnType status_check = C_NOT_OK;

    // make the rs output
    status_check= Mcal_GPIO_enuInitOutputPin(LCD_RS_PORT , LCD_RS_PIN);
    if(status_check==C_NOT_OK){
        return C_NOT_OK ;
    }
    status_check= Mcal_GPIO_enuInitOutputPin(LCD_EN_PORT , LCD_EN_PIN);
    if(status_check==C_NOT_OK){
        return C_NOT_OK ;
    }
    // make pins output
    for(u8 Current_Pin =0 ; Current_Pin< LCD_DATA_PINS_COUNT ;Current_Pin++) {

        status_check=Mcal_GPIO_enuInitOutputPin(LCD_DATA_PORT ,(GPIO_PinNum_t)(LCD_DATA_START_PIN + Current_Pin));

    }

        if(status_check==C_NOT_OK){
            return C_NOT_OK;
        }    


        Mcal_GPIO_enuSetPinValue(LCD_RS_PORT,LCD_RS_PIN,GPIO_LOW);

    return C_OK;
}


