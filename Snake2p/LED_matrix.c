#include <REGX52.H>
#include <INTRINS.H>

void KED_matrix_delay(unsigned int t)
{
	unsigned char i, j;
	while(t--)
	{
		_nop_();
		i = 2;
		j = 199;
		do
		{
			while (--j);
		}
		while (--i);
	}
}

void _74HC595_writeByte(unsigned char Byte)  //≈‰÷√“∆Œªºƒ¥Ê∆˜
{
    unsigned int i;
    for (i = 0; i < 8; i++)
    {
        P3_4 = Byte & (0x80 >> i);
        P3_6 = 0; P3_6 = 1; P3_6 = 0;
    }
    P3_5 = 0; P3_5 = 1;P3_5 = 0;
}

void matrixLED_showColumn(unsigned char x, unsigned char Data)
{
    _74HC595_writeByte(Data);
    P0 = ~(0x80 >> x);
    KED_matrix_delay(1);
    P0 = 0xFF;
}

void matrixLED_showXY(unsigned char x, unsigned char y)
{
	unsigned char Data;
	Data = (0x01 << y);
    _74HC595_writeByte(Data);
    P0 = ~(0x80 >> x);
	KED_matrix_delay(1);
    P0 = 0xFF;
}