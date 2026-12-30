/* I²C communication
Aim: Interface a 24C02 EEPROM using I²C.

Connections:
PIC16F877A	EEPROM 24C02
RC3 (pin 18)	SCL
RC4 (pin 23)	SDA
+5 V	VCC
GND	GND

Add 4.7 k? pull-up resistors on SDA and SCL. Connect A0, A1 and A2 to GND and WP to GND.  */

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

void I2C_Init(void)
{
    TRISCbits.TRISC3 = 1;
    TRISCbits.TRISC4 = 1;

    SSPSTAT = 0x80;
    SSPCON = 0x28;

    SSPADD = 49;
}

void I2C_Start(void)
{
    SEN = 1;
    while(SEN);
}

void I2C_Stop(void)
{
    PEN = 1;
    while(PEN);
}

unsigned char I2C_Write(unsigned char data)
{
    SSPBUF = data;

    while(SSPSTATbits.BF);

    while(SSPCON2bits.ACKEN);

    return SSPCON2bits.ACKSTAT;
}

void main(void)
{
    I2C_Init();

    while(1)
    {
        I2C_Start();

        I2C_Write(0xA0);  // EEPROM write address

        I2C_Write(0x00);  // Memory location

        I2C_Write(0x25);  // Data

        I2C_Stop();

        __delay_ms(1000);
    }
}