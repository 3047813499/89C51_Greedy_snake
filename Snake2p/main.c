#include <REGX52.H>
#include "LED_matrix.h"
#include "TIME_timer0.h"

int x1[11], y1[11];			//Player1_bodyXY
int x2[11], y2[11];			//Player2_bodyXY
int tempX = 0, tempY = 4;
int fX, fY;
int DIR1 = 4, length1 = 3;	//Player1_set
int DIR2 = 4, length2 = 3;	//Player2_set
int i, j, Game = 0;			//temp

void main()
{
    Timer0_Init();
	Uart_init();

	for (i = 0; i < length1; i++) 
	{
		x1[i] = 3; y1[i] = 2;
		x2[i] = 3; y2[i] = 5;
	}
	fX = tempX;
	fY = tempY;
    while(Game == 0)
    {
		for (i = 0; i < length1; i++) 
		{
			matrixLED_showXY(x1[i], y1[i]);
		}
		for (i = 0; i < length2; i++) 
		{
			matrixLED_showXY(x2[i], y2[i]);
		}	
		matrixLED_showXY(fX, fY);		
    }
	while(Game == 1)
	{
		matrixLED_showColumn(3, 0xFF);
	}
	while(Game == 2)
	{
		matrixLED_showColumn(1, 0xFF);
		matrixLED_showColumn(6, 0xFF);
	}
}


void Timer0_Intr() interrupt 1	//*线程
{
    static unsigned int T0count = 0;
    T0count++;
	TL0 = 0x66;		//设置定时初值
	TH0 = 0xFC;		//设置定时初值

//*temp随机模块
	
	tempX++;
	tempY++;
	if(tempX > 8) tempX = 0;
	if(tempY > 8) tempY = 0;
	
//*控制模块
	//Player1
	P1 = 0xFF;	//刷新检测
	P1_2 = 0;
	if (DIR1 != 2 && P1_7 == 0) DIR1 = 1;
	if (DIR1 != 1 && P1_5 == 0) DIR1 = 2;
	P1 = 0xFF;
	P1_3 = 0;
	if (DIR1 != 4 && P1_6 == 0) DIR1 = 3;
	P1 = 0xFF;
	P1_1 = 0;
	if (DIR1 != 3 && P1_6 == 0) DIR1 = 4;    

	if (y1[0] > 7) y1[0] = 0;
	if (y1[0] < 0) y1[0] = 7;
	if (x1[0] > 7) x1[0] = 0;
	if (x1[0] < 0) x1[0] = 7;
	if (y2[0] > 7) y2[0] = 0;
	if (y2[0] < 0) y2[0] = 7;
	if (x2[0] > 7) x2[0] = 0;
	if (x2[0] < 0) x2[0] = 7;	

//*帧模块

    if (T0count >= 300)		//speed = 300
    {
		T0count = 0;

	//身体模型排列
		for (i = length1 - 1; i >= 0; i--)		//!此处不应该是前先变后赋值，应该后先赋值前再变
		{
			x1[i + 1] = x1[i];
			y1[i + 1] = y1[i];
		}
		for (i = length2 - 1; i >= 0; i--)
		{
			x2[i + 1] = x2[i];
			y2[i + 1] = y2[i];
		}

	//检测模块
		for (i = 1; i < length1; i++)	//player1
		{
			switch (DIR1)
			{
				case 1: 
				if
				(
					y1[0] + 1 == y1[i] && x1[0] == x1[i] ||
					y1[0] + 1 == y2[i] && x1[0] == x2[i]
				)
				Game = 2; break; //+1-1为检测不同方向前面一格有无障碍
				case 2: 
				if
				(
					y1[0] - 1 == y1[i] && x1[0] == x1[i] ||
					y1[0] - 1 == y2[i] && x1[0] == x2[i]
				)
				Game = 2; break;
				case 3: 
				if
				(
					x1[0] - 1 == x1[i] && y1[0] == y1[i] ||
					x1[0] - 1 == x2[i] && y1[0] == y2[i]
				)
				Game = 2;break;
				case 4: 
				if
				(
					x1[0] + 1 == x1[i] && y1[0] == y1[i] ||
					x1[0] + 1 == x2[i] && y1[0] == y2[i]
				)
				Game = 2;break;
			}
		}
		for (i = 1; i < length2; i++)	//player2
		{
			switch (DIR2)
			{
				case 1: 
				if
				(
					y2[0] + 1 == y2[i] && x2[0] == x2[i] ||
					y2[0] + 1 == y1[i] && x2[0] == x1[i]
				)
				Game = 1; break; //+1-1为检测不同方向前面一格有无障碍
				case 2: 
				if
				(
					y2[0] - 1 == y2[i] && x2[0] == x2[i] ||
					y2[0] - 1 == y1[i] && x2[0] == x1[i]
				)
				Game = 1; break;
				case 3: 
				if
				(
					x2[0] - 1 == x2[i] && y2[0] == y2[i] ||
					x2[0] - 1 == x1[i] && y2[0] == y1[i]
				)
				Game = 1;break;
				case 4: 
				if
				(
					x2[0] + 1 == x2[i] && y2[0] == y2[i] ||
					x2[0] + 1 == x1[i] && y2[0] == y1[i]
				)
				Game = 1;break;
			}
		}

	//行为模块
		//Player1
		switch (DIR1)
		{
			case 1: y1[0] = y1[0] + 1; if(y1[0] == fY && x1[0] == fX) {fX = tempY;fY = tempX;length1++;} break;
			case 2: y1[0] = y1[0] - 1; if(y1[0] == fY && x1[0] == fX) {fX = tempX;fY = tempY;length1++;} break;
			case 3: x1[0] = x1[0] - 1; if(x1[0] == fX && y1[0] == fY) {fX = tempY;fY = tempX;length1++;} break;
			case 4: x1[0] = x1[0] + 1; if(x1[0] == fX && y1[0] == fY) {fX = tempX;fY = tempY;length1++;} break;
		}
		switch (DIR2)
		{
			case 1: y2[0] = y2[0] + 1; if(y2[0] == fY && x2[0] == fX) {fX = tempY;fY = tempX;length2++;} break;
			case 2: y2[0] = y2[0] - 1; if(y2[0] == fY && x2[0] == fX) {fX = tempX;fY = tempY;length2++;} break;
			case 3: x2[0] = x2[0] - 1; if(x2[0] == fX && y2[0] == fY) {fX = tempY;fY = tempX;length2++;} break;
			case 4: x2[0] = x2[0] + 1; if(x2[0] == fX && y2[0] == fY) {fX = tempX;fY = tempY;length2++;} break;
		}
    }
}

void Uartintr() interrupt 4
{
    if (RI == 1)
	{
		DIR2 = SBUF;
		RI = 0;
	}
}