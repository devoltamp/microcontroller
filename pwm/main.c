#include <reg51.h>

sbit PWM = P1^0;

/* on time gets over --> pull PWM pin low */
void tmr0_isr(void) interrupt 1 {
    TR0 = 0;        /* stop timer 0 until next period comes */
    PWM = 0;
}

/* switching period (0.5ms) gets over --> & start next pulse */
void tmr1_isr(void) interrupt 3 {
    TH1 = 0xFE;
    TL1 = 0x0C;
    TH0 = 0xFF;
    TL0 = 0x06;

    PWM = 1;        /* pwm pin high */
    TR0 = 1;        /* start timer 0 to time T_on */
}

void main(void) {
    PWM = 0;
    TMOD = 0x11;    /* timer 0, 1 -- 16bit */

    TH1 = 0xFE;
    TL1 = 0x0C;

    ET0 = 1;        /* enable timer 0 interrupt */
    ET1 = 1;        /* enable timer 1 interrupt */
    EA  = 1;        /* enable global interrupts */

    TR1 = 1;        /* start timer 1 */

    while (1) {
        ;
    }
}
