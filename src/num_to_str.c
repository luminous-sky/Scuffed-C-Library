#include "num_to_str.h"


int custom_itoa(int num, char *buf) {
    // Check for negative values
    int bufOffset = 0;
    int multiplier = 1;
    if (num < 0) {
        multiplier = -1;

        buf[0] = '-';
        bufOffset++;
        buf++;
    }

    char *cur = buf;

    // Write in reverse order
    do {
        *cur = multiplier*(num % 10) + '0';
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


int custom_ftoa(double num, char *buf) {
    // Check for negative values
    int bufOffset = 0;
    int multiplier = 1;
    if (num < 0) {
        multiplier = -1;

        buf[0] = '-';
        bufOffset++;
        buf++;
    }


    // Convert the integer portion of the number
    double part = num;
    char *cur = buf;

    // Reverse order
    do {
        *cur = multiplier*((int) part % 10) + '0';
        part /= 10;

        cur++;
    } while ((int) part);

    // Reverse digits
    int intLen = cur - buf;

    for (int i = 0; i < intLen / 2; i++) {
        char temp = buf[i];

        buf[i] = buf[intLen - i-1];
        buf[intLen - i-1] = temp;
    }

    bufOffset += intLen;
    buf += intLen;
    
    bufOffset++;
    buf[0] = '.';
    buf++;


    // Convert the floating point portion of the number
    part = num * 10;
    cur = buf;

    // 6 decimal places by default
    for (int i = 0; i < 6; i++) {
        *cur = multiplier*((int) part % 10) + '0';
        part *= 10;

        cur++;
    }

    int floatLen = cur - buf;
    buf[floatLen] = '\0';


    return floatLen + bufOffset;
}
