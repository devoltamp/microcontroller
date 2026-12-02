/* transmit string & echo received character -- it's not bad as it looks */
#include <reg51.h>

void uart_init(void) {
    TMOD = 0x20;        /* timer 1 -- 8bit autoreload */
    TH1  = 0xFD;        /* 253 -- 9600 baud rate */
    SCON = 0x50;        /* mode 1 (8-bit UART), REN = 1 */
    TR1  = 1;           /* start timer 1 */
}

void uart_tx(unsigned char ch) {
    SBUF = ch;          /* load byte into transmit buffer */
    while (TI == 0);    /* wait until transmission completes */
    TI = 0;             /* clear transmit interrupt flag */
}

unsigned char uart_rx(void) {
    while (RI == 0);    /* wait until a byte arrives */
    RI = 0;             /* clear receive interrupt flag */
    return SBUF;        /* return received byte */
}

void uart_tx_str(char *str) {
    while (*str) {
        uart_tx(*str++);
    }
}

void main(void) {
    unsigned char rx_data;
    uart_init();
    uart_tx_str("Hello There!\r\n");

    while (1) {
        rx_data = uart_rx();    /* receive character */
        uart_tx(rx_data);       /* echo back */
    }
}
