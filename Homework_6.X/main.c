/*
 * File:   main.c
 * Author: skyler
 *
 * Created on February 23, 2026, 9:53 PM
 */


#include <xc.h>
#pragma config OSC = IRCIO
#pragma config MCLRE = ON
#pragma config LVP = OFF
#pragma config WDTEN = OFF

#define _XTAL_FREQ 8000000

void timer0_init(void) {
    T0CONbits.TMR0ON = 0;   // Stop Timer0
    T0CONbits.T016BIT = 1;   // Configured as an 8-bit timer 1- 8 bit 0- 16 bit
    T0CONbits.T0CS   = 0;   // Internal instruction cycle clock (CLKOUT)
    T0CONbits.PSA    = 0;   // Timer0 prescaler is assigned
    T0CONbits.T0PS   = 0b010; // 1:8 Prescaler
    
    TMR0L = 0;              // Preload for 1ms @ 8MHz
    INTCONbits.TMR0IF = 0;  // Clear interrupt flag
    T0CONbits.TMR0ON = 1;   // Start Timer0
}

void led_init(){
     //4 LED PINS set to output and turned off
    //RD0-3 are set to output
    TRISD = 0xF0; //Keep other 4 TRIS D pins at 1 for input
    
    PORTDbits.RD0 = 0;
    PORTDbits.RD1 = 0;
    PORTDbits.RD2 = 0;
    PORTDbits.RD3 = 0;
}

void main(void) {
    timer0_init();
    led_init();
    
    while(1){
        if(INTCONbits.TMR0IF){
            TMR0L = 0;              // Preload for 1ms @ 8MHz
            INTCONbits.TMR0IF = 0;
            
            LATD = (LATD << 1);          // Shift the "1" to the left
            if (LATD == 0 || LATD > 8) LATD = 1; //hits bit 4, reset to RD0
        }
    }
    return;
}
