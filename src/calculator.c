#include "stdio.h"

const float MIN_NUM = -10000000000.0;
const float MAX_NUM = 10000000000.0;

const char *MIN_STRING = "Number is too small. Please enter a number greater than -10,000,000,000\n";
const char *MAX_STRING = "Number is too large. Please enter a number less than 10,000,000,000.\n";

const char *MIN_CLAMP_STRING = "The result was too small and was rounded to -10,000,000,000\n";
const char *MAX_CLAMP_STRING = "The result was too large and was rounded to 10,000,000,000\n";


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

float readNumber(const char *inputString) {
    float num = 0.0;
    
    while (true) {
        custom_printf("%s ", inputString);
        custom_scanf("%f", &num);

        if (num > MAX_NUM) {
            custom_printf(MAX_STRING);
            continue;
        }

        if (num < MIN_NUM) {
            custom_printf(MIN_STRING);
            continue;
        }

        break;
    }

    return num;
}

double clampNumber(double num) {
    if (result > MAX_NUM) {
        custom_printf(MAX_CLAMP_STRING);
        return MAX_NUM;
    } else if (result < MIN_NUM) {
        custom_printf(MIN_CLAMP_STRING);
        return MIN_NUM;
    }

    return num;
}

void input() {
    custom_printf("Current result: %f\n", result);
    float num = readNumber("New number:");
    result = num;
}


void add() {
    custom_printf("Current result: %f\n", result);
            
    float num = readNumber("Number to add:");
    result += num;
    result = clampNumber(result);
}

void subtract() {
    custom_printf("Current result: %f\n", result);
            
    float num = readNumber("Number to subtract:");
    result -= num;
    result = clampNumber(result);
}

void multiply() {
    custom_printf("Current result: %f\n", result);
            
    float num = readNumber("Number to multiply:");
    result *= num;
    result = clampNumber(result);
}

void divide() {
    custom_printf("Current result: %f\n", result);
            
    float num = readNumber("Number to divide:");
    result /= num;
    result = clampNumber(result);
}


int main() {
    custom_printf("=== Calculator ===\n");

    while (true) {
        int option = menu();
        custom_printf("\n");

        switch (option) {
            case 0:
                custom_printf("Closing calculator...\n");
                return 0;

            case 1:
                input();
                break;

            case 2:
                add();
                break;

            case 3:
                subtract();
                break;

            case 4:
                multiply();
                break;

            case 5:
                divide();
                break;

            default:
                custom_printf("Unknown option selected. Exiting program...\n");
                return 1;
        }

        custom_printf("\n");
    }

    return 0;
}
