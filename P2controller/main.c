#include <REGX52.H>
#include "FTP_uart.h"

int DIR = 4;

void main()
{
    Uart_init();

    while (1)
    {
        //*¿ØÖÆÄ£¿é
        //Player2
        P1 = 0xFF;	//Ë¢ÐÂ¼ì²â
        P1_2 = 0;
        if (DIR != 2 && P1_7 == 0)
        {
            DIR = 1;
            Uart_sendByte(1);
        } 
        if (DIR != 1 && P1_5 == 0) 
        {
            DIR = 2;
            Uart_sendByte(2);
        }
        P1 = 0xFF;
        P1_3 = 0;
        if (DIR != 4 && P1_6 == 0) 
        {
            Uart_sendByte(3);
            DIR = 3;
        }
        P1 = 0xFF;
        P1_1 = 0;
        if (DIR != 3 && P1_6 == 0) 
        {
            Uart_sendByte(4);    
            DIR = 4;
        }
    }
    
}


void Uartintr() interrupt 4
{
    if(RI)
    {
            RI = 0;               
    }
}
