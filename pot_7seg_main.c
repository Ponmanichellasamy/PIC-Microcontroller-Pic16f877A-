#include <xc.h>

#define _XTAL_FREQ 20000000

// CONFIGURATION BITS
#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = ON
#pragma config BOREN = ON
#pragma config LVP = OFF
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

// COMMON CATHODE 7-SEGMENT PATTERNS
// RD0=A, RD1=B, RD2=C, RD3=D
// RD4=E, RD5=F, RD6=G, RD7=DP

unsigned char seg_code[10] =
{
    0x3F,  // 0
    0x06,  // 1
    0x5B,  // 2
    0x4F,  // 3
    0x66,  // 4
    0x6D,  // 5
    0x7D,  // 6
    0x07,  // 7
    0x7F,  // 8
    0x6F   // 9
};

// VARIABLES
unsigned int adc_value;
unsigned int temperature;

unsigned char digit[4];

//----------------------------------
// ADC INITIALIZATION
//----------------------------------

void ADC_Init()
{
    TRISAbits.TRISA0 = 1;

    ADCON0 = 0x81;
    ADCON1 = 0x8E;

    __delay_ms(2);
}

//----------------------------------
// ADC READ
//----------------------------------

unsigned int ADC_Read()
{
    __delay_us(20);

    GO_nDONE = 1;

    while(GO_nDONE);

    return ((ADRESH << 8) | ADRESL);
}

//----------------------------------
// DISPLAY INITIALIZATION
//----------------------------------

void Display_Init()
{
    TRISD = 0x00;

    // RB0, RB1, RB2, RB3 OUTPUT
    TRISB = 0xF0;

    PORTD = 0x00;
    PORTB = 0x00;
}

//----------------------------------
// TEMPERATURE CONVERSION
//----------------------------------

void Convert_Temperature()
{
    digit[0] = temperature / 1000;

    digit[1] = (temperature / 100) % 10;

    digit[2] = (temperature / 10) % 10;

    digit[3] = temperature % 10;
}

//----------------------------------
// FOUR DIGIT DISPLAY SCANNING
//----------------------------------

void Display_Scan()
{
    unsigned char i;
    unsigned char pattern;

    for(i = 0; i < 4; i++)
    {
        // Turn OFF all digits
        PORTB = 0x00;

        // Get digit pattern
        pattern = seg_code[digit[i]];

        // Decimal point after third digit
        if(i == 2)
        {
            pattern = pattern | 0x80;
        }

        // Send segment data
        PORTD = pattern;

        // Enable selected digit
        PORTB = (1 << i);

        __delay_ms(2);
    }

    // Turn OFF all digits
    PORTB = 0x00;
}

//----------------------------------
// MAIN PROGRAM
//----------------------------------

void main()
{
    ADC_Init();

    Display_Init();

    while(1)
    {
        // Read LM35 ADC value
        adc_value = ADC_Read();

        // Convert ADC into temperature
        // Result is in 0.1 degree Celsius

        temperature =
        (unsigned int)(((unsigned long)adc_value * 5000UL
                        + 511UL) / 1023UL);

        // Separate into four digits
        Convert_Temperature();

        // Refresh display continuously
        for(unsigned char j = 0; j < 25; j++)
        {
            Display_Scan();
        }
    }
}