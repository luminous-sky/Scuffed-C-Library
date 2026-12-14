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
    if (num < 0.0) {
        multiplier = -1;

        buf[0] = '-';
        bufOffset++;
        buf++;
    }


    // Convert the integer portion of the number
    double part = num;
    char *cur = buf;

    // Read in reverse order
    do {
        // Discard invalid digits
        int digit = multiplier * ((long long) part % 10);
        if (digit < 0) {
            *cur = '0';
        } else {
            *cur = digit + '0';
        }

        part /= 10;
        cur++;
    } while ((long long) part);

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
    // Remove as much of the integer portion as possible to fit into 64-bits
    part = num;
    while (part > CUSTOM_LL_MAX_10) {
        unsigned long long remove = (unsigned long long) (part / CUSTOM_LL_MAX_10);
        part -= (double) remove * CUSTOM_LL_MAX_10;
    }

    // Remove as much as possible to get more decimal digits free
    long long upperBound = CUSTOM_LL_MAX_10 / 1000000;
    while (part > upperBound) {
        unsigned long long remove = (unsigned long long) (part / upperBound);
        part -= (double) remove * upperBound;
    }

    part *= 10;
    
    cur = buf;

    // 6 decimal places by default
    for (int i = 0; i < 6; i++) {
        *cur = multiplier*((long long) part % 10) + '0';
        part *= 10;

        cur++;
    }

    int floatLen = cur - buf;
    buf[floatLen] = '\0';


    return floatLen + bufOffset;
}
