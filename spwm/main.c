/* interface single-phase spwm inverter */
#include <reg51.h>

sbit PWM_POS = P1^0;
sbit PWM_NEG = P1^1;

/* 65536 - 350 * |sin(2 * pi * 50 * t)| -- in radians */
code unsigned int load_count[40] = {
    /* +ve */
    65536, 65481, 65428, 65377, 65330, 65289, 65253, 65224, 65203, 65190,
    65186, 65190, 65203, 65224, 65253, 65289, 65330, 65377, 65428, 65481,

    /* -ve */
    65536, 65481, 65428, 65377, 65330, 65289, 65253, 65224, 65203, 65190,
    65186, 65190, 65203, 65224, 65253, 65289, 65330, 65377, 65428, 65481
};

volatile unsigned char i = 0;

/* fires when ON-time (t_on) expires -> turns PWM OFF */
void tmr0_isr(void) interrupt 1 {
    TR0 = 0;
    PWM_POS = 0;
    PWM_NEG = 0;
}

/* fires every Ts = 0.5 ms -> starts next PWM pulse */
void tmr1_isr(void) interrupt 3 {
    unsigned int val;

    /* 1. reload timer 1 for next 0.5ms */
    TH1 = 0xFE;
    TL1 = 0x0C;

    /* 2. turn ON the appropriate H-bridge leg (skip if duty cycle == 0) */
    val = load_count[i];
    if (val < 65535) {
        TH0 = (unsigned char)(val >> 8);
        TL0 = (unsigned char)(val & 0xFF);

        if (i < 20) {
            PWM_POS = 1;
            PWM_NEG = 0;
        } else {
            PWM_POS = 0;
            PWM_NEG = 1;
        }
        TR0 = 1;        /* start timer 0 to time t_on */
    } else {
        PWM_POS = 0;
        PWM_NEG = 0;
    }

    /* 3. advance sample index (0 to 39) */
    i++;
    if (i >= 40) {
        i = 0;
    }
}

void main(void) {
    PWM_POS = 0;
    PWM_NEG = 0;

    TMOD = 0x11;        /* timer 0, 1 -- both 16 bit */

    TH1 = 0xFE;         /* 0.5 ms */
    TL1 = 0x0C;

    ET0 = 1;            /* enable timer 0 interrupt */
    ET1 = 1;            /* enable timer 1 interrupt */
    EA  = 1;            /* enable global interrupts */

    TR1 = 1;            /* start timer 1 carrier */

    while (1) {
        ;
    }
}
