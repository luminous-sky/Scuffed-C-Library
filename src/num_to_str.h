#ifndef NUM_TO_STR_H
#define NUM_TO_STR_H

static const float FLOAT_MAX = 3.402823466e+38F;
static const long long CUSTOM_LL_MAX = 9223372036854775807;
static const long long CUSTOM_LL_MAX_10 = 9000000000000000000;

int custom_itoa(int num, char *buf);
int custom_ftoa(double num, char *buf);

#endif
