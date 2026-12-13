#include "num_to_str.h"


int itoa(int num, char *buf) {
    // Check for negative values
    int bufOffset = 0;
    if (num < 0) {
        num *= -1;

        buf[0] = '-';
        bufOffset++;
        buf++;
    }

    char *cur = buf;

    // Write in reverse order
    do {
        *cur = (num % 10) + '0';
        num /= 10;

        cur++;
    } while (num);

    // Reverse digits and null terminate
    int length = cur - buf;

    for (int i = 0; i < length / 2; i++) {
        char temp = buf[i];

        buf[i] = buf[length - i-1];
        buf[length - i-1] = temp;
    }

    buf[length] = '\0';

    // Return length
    return length + bufOffset;
}
