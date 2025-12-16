#include <REGX52.H>

void Uart_init(void)		//9600bps@11.0592MHz
{
	PCON &= 0x7F;		//电源寄存器设置
	SCON = 0x50;		//0x40为单工
	TMOD &= 0x0F;		//清除定时器1模式位
	TMOD |= 0x20;		//设定定时器1为8位自动重装方式
	TL1 = 0xFD;		//设定定时初值
	TH1 = 0xFD;		//设定定时器重装值
	ET1 = 0;		//禁止定时器1中断
	TR1 = 1;		//启动定时器1
	EA = 1;			//允许中断
	ES = 1;			//串口中断
}

void Uart_sendByte(unsigned char Byte)	//传输数据Byte
{
    SBUF = Byte;
    while(TI == 0); //占用检测传输是否完成
    TI = 0;			//复位
}

/*
void Uartintr() interrupt 4
{
    if (RI == 1)
	{
		P2 = SBUF;
		UartSendByte(SBUF);
		RI = 0;
	}
}
*/