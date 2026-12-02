#include <reg51.h>

sbit LED = P1^0;

void tmr0_counter_isr(void) interrupt 1 {
    LED = ~LED;         /* after 100 bottles */
}

void main(void)
{
    LED = 0;
    TMOD = 0x06;        /* counter 0, 8bit auto-reload */
    TH0  = 0x9C;        /* reload value --> 256 - 100 = 156 (0x9C) */
    TL0  = 0x9C;        /* load initial count value */
    ET0  = 1;           /* enable counter 0 interrupt */
    EA   = 1;           /* enable global interrupts */
    TR0  = 1;           /* start Counter 0 -- P3.4 */

    while (1){
        ;
    }
}
