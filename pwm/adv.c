/* keypad Controlled PWM Generator */
#include <reg51.h>

sbit PWM = P3^0;            /* PWM output pin */
sfr KEYPAD_PORT = P1;       /* both rows & col. */

bit now_scan = 0;           /* set every 50 ms by Timer 1 ISR */
bit pwm_enabled = 0;        /* 1 = PWM active, 0 = stopped/withdrawn */
bit on_off_flag = 0;        /* 0 = next phase is ON, 1 = next phase is OFF */

unsigned char on_time_h  = 0xFF;
unsigned char on_time_l  = 0xCE;
unsigned char off_time_h = 0xFC;
unsigned char off_time_l = 0x2A;

unsigned char sw_no = 0;

void scan_matrix(void);
void set_pwm_duty(unsigned char switch_num);

/* alternates ON and OFF intervals for 1000 Hz PWM */
void tmr0_isr(void) interrupt 1 {
    if (!pwm_enabled) {
        TR0 = 0;
        PWM = 0;
        on_off_flag = 0;
        return;
    }

    if (on_off_flag == 0) {
        PWM = 1;
        TH0 = on_time_h;
        TL0 = on_time_l;
        on_off_flag = 1;
    } else {
        PWM = 0;
        TH0 = off_time_h;
        TL0 = off_time_l;
        on_off_flag = 0;
    }
}

/* triggers every 50 ms (0x3CB0) to scan keypad */
void tmr1_isr(void) interrupt 3 {
    TH1 = 0x3C;
    TL1 = 0xB0;
    now_scan = 1;
}

void set_pwm_duty(unsigned char switch_num) {
    unsigned int on_counts;
    unsigned int off_counts;
    unsigned int reload_on;
    unsigned int reload_off;
    unsigned char duty_pct;

    /* switch 16: stop PWM */
    if (switch_num == 16) {
        pwm_enabled = 0;
        TR0 = 0;
        PWM = 0;
        return;
    }

    /* switches 1..15 -> 5%, 10%, ..., 75% */
    if (switch_num >= 1 && switch_num <= 15) {
        duty_pct = switch_num * 5;
        on_counts  = (unsigned int)duty_pct * 10U;      /* 50 to 750 counts  */
        off_counts = 1000U - on_counts;                 /* 950 to 250 counts */

        reload_on  = 65536UL - on_counts;
        reload_off = 65536UL - off_counts;

        EA = 0;
        on_time_h  = (unsigned char)(reload_on >> 8);
        on_time_l  = (unsigned char)(reload_on & 0xFF);
        off_time_h = (unsigned char)(reload_off >> 8);
        off_time_l = (unsigned char)(reload_off & 0xFF);

        if (!pwm_enabled) {
            pwm_enabled = 1;
            on_off_flag = 0;
            PWM = 1;
            TH0 = on_time_h;
            TL0 = on_time_l;
            on_off_flag = 1;
            TR0 = 1;
        }
        EA = 1;
    }
}

void scan_matrix(void) {
    unsigned char r, c;

    for (r = 0; r < 4; r++) {
        KEYPAD_PORT = ~(1 << r);                    /* ∀r = 0 */

        for (c = 0; c < 4; c++) {
            if (!(KEYPAD_PORT & (0x10 << c))) {     /* each column shifts */
                KEYPAD_PORT = 0xFF;
                sw_no = (r * 4) + c + 1;
                set_pwm_duty(sw_no);
                return;
            }
        }
    }

    KEYPAD_PORT = 0xFF;
}

void main(void) {
    PWM = 0;
    KEYPAD_PORT = 0xFF;

    TMOD = 0x11;        /* timer 0, 1 -- 16 bit */

    TH1 = 0x3C;         /* ~ 50ms scan period */
    TL1 = 0xB0;

    ET0 = 1;
    ET1 = 1;
    EA  = 1;

    TR1 = 1;

    while (1) {
        if (now_scan) {
            now_scan = 0;
            scan_matrix();
        }
    }
}
