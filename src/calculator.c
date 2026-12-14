#include "stdio.h"

const float MIN_NUM = -10000000000.0;
const float MAX_NUM = 10000000000.0;

const char *MIN_STRING = "Number is too small. Please enter a number greater than -10,000,000,000\n";
const char *MAX_STRING = "Number is too large. Please enter a number less than 10,000,000,000.\n";


double result = 0.0;

int menu() {
    custom_printf("The current result is: %f\n", result);
    custom_printf("What operation would you like to do?\n");

    custom_printf("0. Exit calculator\n");
    custom_printf("1. Input a number\n");
    custom_printf("2. Add a number\n");
    custom_printf("3. Subtract a number\n");
    custom_printf("4. Multiply a number\n");
    custom_printf("5. Divide a number\n");

    int option = -1;
    while (true) {
        custom_printf("Operation (1-5, 0 to exit): ");
        custom_scanf("%d", &option);

        if (option >= 0 && option <= 5) break;
        custom_printf("Invalid option. Please type a number between 1 and 5.\n");
    }

    return option;
}

void input() {
    custom_printf("Current result: %f\n", result);

    float num = 0.0;
    while (true) {
        custom_printf("New number: ");
        custom_scanf("%f", &num);

        if (num > MAX_NUM) {
            custom_printf(MAX_STRING);
            continue;
        }

        if (num < MIN_NUM) {
            custom_printf(MIN_STRING);
            continue;
        }

        result = num;
        break;
    }
}


void add() {
    custom_printf("Current result: %f\n", result);
            
    float num = 0.0;
    while (true) {
        custom_printf("Number to add: ");
        custom_scanf("%f", &num);

        if (num > MAX_NUM) {
            custom_printf(MAX_STRING);
            continue;
        }

        if (num < MIN_NUM) {
            custom_printf(MIN_STRING);
            continue;
        }

        result += num;
        if (result > MAX_NUM) {
            result = MAX_NUM;
        } else if (result < MIN_NUM) {
            result = MIN_NUM;
        }

        break;
    }
}

void subtract() {
    custom_printf("Current result: %f\n", result);
            
    float num = 0.0;
    while (true) {
        custom_printf("Number to subtract: ");
        custom_scanf("%f", &num);

        if (num > MAX_NUM) {
            custom_printf(MAX_STRING);
            continue;
        }

        if (num < MIN_NUM) {
            custom_printf(MIN_STRING);
            continue;
        }

        result -= num;
        if (result > MAX_NUM) {
            result = MAX_NUM;
        } else if (result < MIN_NUM) {
            result = MIN_NUM;
        }

        break;
    }
}

void multiply() {
    custom_printf("Current result: %f\n", result);
            
    float num = 0.0;
    while (true) {
        custom_printf("Number to multiply: ");
        custom_scanf("%f", &num);

        if (num > MAX_NUM) {
            custom_printf(MAX_STRING);
            continue;
        }

        if (num < MIN_NUM) {
            custom_printf(MIN_STRING);
            continue;
        }

        result *= num;
        if (result > MAX_NUM) {
            result = MAX_NUM;
        } else if (result < MIN_NUM) {
            result = MIN_NUM;
        }

        break;
    }
}

void divide() {
    custom_printf("Current result: %f\n", result);
            
    float num = 0.0;
    while (true) {
        custom_printf("Number to divide: ");
        custom_scanf("%f", &num);

        if (num > MAX_NUM) {
            custom_printf(MAX_STRING);
            continue;
        }

        if (num < MIN_NUM) {
            custom_printf(MIN_STRING);
            continue;
        }

        result /= num;
        if (result > MAX_NUM) {
            result = MAX_NUM;
        } else if (result < MIN_NUM) {
            result = MIN_NUM;
        }

        break;
    }
}


int main() {
    custom_printf("=== Calculator ===\n");

    while (true) {
        int option = menu();
        switch (option) {
            case 0: {
                custom_printf("Closing calculator...\n");
                return 0;
            }

            case 1: {
                input();
                break;
            }

            case 2: {
                add();
                break;
            }

            case 3: {
                subtract();
                break;
            }

            case 4: {
                multiply();
                break;
            }

            case 5: {
                divide();
                break;
            }

            default: {
                custom_printf("Unknown option selected. Exiting program...\n");
                return 1;
            }
        }
    }

    return 0;
}
