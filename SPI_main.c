#include <xc.h>

#define _XTAL_FREQ 20000000

// Configuration bits
#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = ON
#pragma config BOREN = ON
#pragma config LVP = OFF
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF


// SPI Initialization
void SPI_Init(void)
{
    // SPI pins
    TRISCbits.TRISC3 = 0;   // RC3 = SCK output
    TRISCbits.TRISC4 = 1;   // RC4 = SDI input
    TRISCbits.TRISC5 = 0;   // RC5 = SDO output

    // RA5 = Slave Select
    TRISAbits.TRISA5 = 0;

    // Make PORTA digital
    ADCON1 = 0x07;

    // SS initially HIGH
    RA5 = 1;

    // SPI configuration
    SSPSTAT = 0x40;
    SSPCON = 0x21;
}


// SPI Write
void SPI_Write(unsigned char data)
{
    SSPBUF = data;

    // Wait until transmission is complete
    while(!SSPSTATbits.BF);

    // Read SSPBUF to clear buffer
    data = SSPBUF;
}


void main(void)
{
    SPI_Init();

    while(1)
    {
        // Select SPI slave/debugger
        RA5 = 0;

        // Send 0x55
        SPI_Write(0x55);

        // Deselect SPI slave/debugger
        RA5 = 1;

        __delay_ms(1000);
    }
}