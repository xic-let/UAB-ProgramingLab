#include <stdio.h>
#include <string.h>
#include <ctype.h>

int romanCharToValue(char roman) {
    switch (roman) {
        case 'I':
            return 1;
        case 'V':
            return 5;
        case 'X':
            return 10;
        case 'L':
            return 50;
        case 'C':
            return 100;
        case 'D':
            return 500;
        case 'M':
            return 1000;
        default:
            return -1;
    }
}

int romanToDecimal(const char *roman) {
    int total = 0;
    int prevValue = 0;

    for (int i = 0; roman[i] != '\0'; i++) {
        char currentChar = toupper(roman[i]);
        int currentValue = romanCharToValue(currentChar);
        if (currentValue == -1) {
            printf("Invalid character in the roman number: %c\n", currentChar);
            return -1;
        }
               if (prevValue < currentValue) {
            total += currentValue - 2 * prevValue;
        } else {
            total += currentValue;
        }
        prevValue = currentValue;
    }
    return total;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Please verify the roman number you want to convert.\n");
        return 1;
    }
    int result = romanToDecimal(argv[1]);
    if (result != -1) {
        printf("The value of the roman number %s is: %d\n", argv[1], result);
    }
    return 0;
}
