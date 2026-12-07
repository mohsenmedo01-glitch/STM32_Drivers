
#ifndef LCD_CONFIG_H_
#define LCD_CONFIG_H_
#include "MCAL/GPIO/Interface.h"


#define LCD_CLEAR_DISPLAY          0x01U

#define LCD_RETURN_HOME            0x02U


#define LCD_ENTRY_MODE_SET         0x04U
#define LCD_ENTRY_INCREMENT        0x02U
#define LCD_ENTRY_SHIFT_ON         0x01U

#define LCD_DISPLAY_CONTROL        0x08U
#define LCD_DISPLAY_ON             0x04U
#define LCD_CURSOR_ON              0x02U
#define LCD_BLINK_ON               0x01U

#define LCD_CURSOR_SHIFT           0x10U
#define LCD_SHIFT_DISPLAY          0x08U
#define LCD_SHIFT_RIGHT            0x04U

#define LCD_FUNCTION_SET           0x20U
#define LCD_8BIT_MODE              0x10U


#define LCD_SET_CGRAM_ADDRESS      0x40U


#define LCD_SET_DDRAM_ADDRESS      0x80U

#define LCD_TOTAL_POSITIONS        16U
#define LCD_SECOND_HALF_START       8U
/* LCD data port is configured below. */
#define LCD_DATA_START_PIN         GPIO_PIN_0
#define LCD_DATA_PINS_COUNT        8U

#define LCD_RS_PORT           GPIO_A
#define LCD_RS_PIN            GPIO_PIN_0

#define LCD_EN_PORT           GPIO_A
#define LCD_EN_PIN            GPIO_PIN_1

#define LCD_DATA_PORT         GPIO_C
#define LCD_DATA_START_PIN    GPIO_PIN_0

#endif
