#include "headfile.h"


uint8_t oled_flag=48;
int a1 = 785,b = 536,c,d;
char text1[20];
void OLEDINIT(void)
{
    OLED_Init();
    OLED_Clear();
    // 在 OLED 上显示“程序”
    OLED_ShowStr(0,4,"->",2);
    OLED_ShowCN(16, 0, 0); // 从坐标 (0,0) 开始，显示 2 个中文字符
    OLED_ShowCN(32, 0, 1); // 从坐标 (0,0) 开始，显示 2 个中文字符
    OLED_ShowStr(48,0,":",2);

    //OLED_ShowStr(0,0,"  ",2);
    OLED_ShowCN(16, 2, 2); // 从坐标 (0,0) 开始，显示 2 个中文字符
    OLED_ShowCN(32, 2, 3); // 从坐标 (0,0) 开始，显示 2 个中文字符
    OLED_ShowStr(48,2,":",2);

    
    OLED_ShowCN(16, 4, 8); // 从坐标 (0,0) 开始，显示 2 个中文字符
    OLED_ShowCN(32, 4, 9); // 从坐标 (0,0) 开始，显示 2 个中文字符    

    
    OLED_ShowStr(48,4,":",2);
    OLED_ShowCN(16, 6, 6); // 从坐标 (0,0) 开始，显示 2 个中文字符
    OLED_ShowCN(32, 6, 7); // 从坐标 (0,0) 开始，显示 2 个中文字符    
    OLED_ShowStr(48,6,":",2);

    
}

void OLED_show(void)
{
    sprintf(text1,"%d   ",(int)yaw);
    OLED_ShowStr(64,0,(uint8_t *)text1,2);
    sprintf(text1,"%d   ",(int)pitch);
    OLED_ShowStr(64,2,(uint8_t *)text1,2);
    sprintf(text1,"%d   ",a1);
    OLED_ShowStr(64,4,(uint8_t *)text1,2);
    sprintf(text1,"%d   ",b);
    OLED_ShowStr(64,6,(uint8_t *)text1,2);
        if(oled_flag==0)
        {
            OLED_ShowStr(0,4,"->",2);
            OLED_ShowStr(0,6,"  ",2);
        }
        else if(oled_flag==1)
        {
            OLED_ShowStr(0,6,"->",2);
            OLED_ShowStr(0,4,"  ",2);            

        }

}

void seting_go(void)
{       
        HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_7);
        printf("@(555,1)\r\n");
}
int d = 0;
void seting_up(void)
{
        oled_flag--;oled_flag %= 2;


}
void seting_left(void)
{
        oled_flag %= 2;
        switch(oled_flag)
        {
            case 0:
                a1-=3;
            printf("@(777,1)\r\n");
                break;
            case 1:
                b-=3;
            printf("@(999,1)\r\n");
                break;
            default:
                break;
        }
}
void seting_right(void)
{
    oled_flag %= 2;
        switch(oled_flag)
        {
            case 0:
                a1+=3;
            printf("@(666,1)\r\n");
                break;
            case 1:
                b+=3;
            printf("@(888,1)\r\n");
                break;
            default:
                break;
        }
}








