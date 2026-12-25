/*
 * File:   Led_main.c
 * Author: acer
 *
 * Created on 23 December, 2026, 3:27 PM
 */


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

void main(void)
{
    TRISBbits.TRISB0 = 0;
    TRISBbits.TRISB1 = 0;
    TRISBbits.TRISB2 = 0;

    PORTBbits.RB0 = 0;
    PORTBbits.RB1 = 0;
    PORTBbits.RB2 = 0;

    while(1)
    {
        PORTBbits.RB0 = 1;
        __delay_ms(2000);
        PORTBbits.RB0 = 0; 
        //__delay_ms(4000);
        PORTBbits.RB1 = 1;
        __delay_ms(2000);
        PORTBbits.RB1 = 0;
        //__delay_ms(4000);
        PORTBbits.RB2 = 1;// LED ON
        __delay_ms(2000);
        PORTBbits.RB2 = 0;
        //__delay_ms(4000);
    }
}