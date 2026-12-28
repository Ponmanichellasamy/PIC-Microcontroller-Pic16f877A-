/*UART Serial Communication
Aim: Send data from PIC16F877A to a computer using UART.

UART is asynchronous serial communication.

Connections:
PIC pin	Function
RC6 (pin 25)	TX
RC7 (pin 26)	RX

For Proteus, connect RC6/TX to Virtual Terminal RX.

UART settings:
- Baud rate: 9600
- Data bits: 8
- Parity: None
- Stop bits: 1 */

#include <xc.h>

#define _XTAL_FREQ 20000000

#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = ON
#pragma config BOREN = ON
#pragma config LVP = OFF
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

void UART_Init(void)
{
    TRISCbits.TRISC6 = 0;
    TRISCbits.TRISC7 = 1;

    SPBRG = 129;

    TXSTA = 0x24;
    RCSTA = 0x90;
}

void UART_Write(char data)
{
    while(!TXIF);

    TXREG = data;
}

void UART_String(const char *str)
{
    while(*str)
    {
        UART_Write(*str++);
    }
}

void main(void)
{
    UART_Init();

    while(1)
    {
        UART_String("This Program is based on UART \r\n");

        __delay_ms(1000);
    }
}