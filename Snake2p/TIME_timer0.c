#include <REGX52.H>

void Timer0_Init(void)		//1毫秒@11.0592MHz
{
	TMOD &= 0xF0;		//设置定时器模式
	TMOD |= 0x01;		//设置定时器模式
	TL0 = 0x66;		//设置定时初值
	TH0 = 0xFC;		//设置定时初值
	TF0 = 0;		//清除TF0标志
	TR0 = 1;		//定时器0开始计时
    ET0 = 1;            //允许中断
    EA = 1;             //允许总中断
}

void Timer1_Init(void)
{
	TMOD &= 0x0F;		//设置定时器模式
	TMOD |= 0x10;		//设置定时器模式
	TL1 = 0x66;		//设置定时初值
	TH1 = 0xFC;		//设置定时初值
	TF1 = 0;		//清除TF1标志
	TR1 = 1;		//定时器1开始计时
    ET1 = 1;            //允许中断
    EA = 1;             //允许总中断
}



/*
void Timer0_Intr() interrupt 1 / 3  //中断
{
    static unsigned int T0count;
    T0count++;
    TL0 = 0x66;		    //设置定时初值
    TH0 = 0xFC;		    //设置定时初值
   if (T0count >= 1000)
    {
        T0count = 0;
        
    }
}
*/