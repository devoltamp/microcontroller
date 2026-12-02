/* ref. https://www.rcet.org.in/uploads/academics/rohini_35110434804.pdf */
#include <reg51.h>

/* ex. rom -- accessed via PSEN/MOVC */
code unsigned char rom_lut[5] = {10, 20, 30, 40, 50};

/* ex. ram @ 0x0000 -- accessed via RD/WR / MOVX */
unsigned char xdata ext_ram_buffer[5] _at_ 0x0000;

void main() {
    unsigned char i;
    unsigned char temp;

    /* copy data from external ROM --> ex. RAM */
    for (i = 0; i < 5; i++) {
        ext_ram_buffer[i] = rom_lut[i];
    }

    /* read back from ex. RAM and send to Port 1 */
    for (i = 0; i < 5; i++) {
        temp = ext_ram_buffer[i];
        P1 = temp;
    }

    while (1){
        ;
    }
}
