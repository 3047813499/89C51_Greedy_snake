#include <REGX52.H>
#include <INTRINS.H>

void Delay10ms()
{
	unsigned char i, j;

	i = 18;
	j = 235;
	do
	{
		while (--j);
	} while (--i);
}


unsigned char matrixKey()
{
	unsigned char KeyNumber = 255;
	
	P1 = 0xFF;//…®√Ë
	P1_3 = 0;
	if (P1_7 == 0){Delay10ms();while (P1_7 == 0);Delay10ms();KeyNumber = 1;}
	if (P1_6 == 0){Delay10ms();while (P1_6 == 0);Delay10ms();KeyNumber = 4;}
	if (P1_5 == 0){Delay10ms();while (P1_5 == 0);Delay10ms();KeyNumber = 7;}
	
	P1 = 0xFF;//…®√Ë
	P1_2 = 0;
	if (P1_7 == 0){Delay10ms();while (P1_7 == 0);Delay10ms();KeyNumber = 2;}
	if (P1_6 == 0){Delay10ms();while (P1_6 == 0);Delay10ms();KeyNumber = 5;}
	if (P1_5 == 0){Delay10ms();while (P1_5 == 0);Delay10ms();KeyNumber = 8;}
	if (P1_4 == 0){Delay10ms();while (P1_4 == 0);Delay10ms();KeyNumber = 0;}
	
	P1 = 0xFF;//…®√Ë
	P1_1 = 0;
	if (P1_7 == 0){Delay10ms();while (P1_7 == 0);Delay10ms();KeyNumber = 3;}
	if (P1_6 == 0){Delay10ms();while (P1_6 == 0);Delay10ms();KeyNumber = 6;}
	if (P1_5 == 0){Delay10ms();while (P1_5 == 0);Delay10ms();KeyNumber = 9;}
	
	return KeyNumber;
}
