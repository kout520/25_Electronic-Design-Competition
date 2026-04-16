#include "headfile.h"

//°´¼ü²ÎÊý
uint8_t key0;
uint8_t key0_last;
uint8_t key1;
uint8_t key1_last;
uint8_t key2;
uint8_t key2_last;
uint8_t key3;
uint8_t key3_last;
uint8_t key_flag = 0;

void key_scan1(void)
{
    key0 = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12);
    key1 = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_13);
    key2 = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_14);
    key3 = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_15);
    if(key0 == 0 && key0_last == 1)
    {
        seting_up();
    }
    if(key1 == 0 && key1_last == 1)
    {
        seting_go();
        
    }
    if(key2 == 0 && key2_last== 1)
    {
        seting_left();
    }
    if(key3 == 0 && key3_last== 1)
    {
        seting_right();
    }

    key0_last = key0;
    key1_last = key1;
    key2_last = key2;
    key3_last = key3;
}



