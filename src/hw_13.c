#include <stdio.h>
#include <string.h>

// 将字符转换为数值（0-9, A-Z -> 0-35）
int charToDigit(char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    } else if (c >= 'A' && c <= 'Z') {
        return c - 'A' + 10;
    } else if (c >= 'a' && c <= 'z') {
        return c - 'a' + 10;
    }
    return -1;
}

// 将数值转换为字符
char digitToChar(int digit) {
    if (digit >= 0 && digit <= 9) {
        return '0' + digit;
    } else if (digit >= 10 && digit <= 35) {
        return 'A' + digit - 10;
    }
    return '?';
}

// 将 M 进制字符串转换为 10 进制整数（使用指针）
long long convertToDecimal(char *str, int base) {
    long long result = 0;
    char *ptr = str;
    
    while (*ptr != '\0') {
        int digit = charToDigit(*ptr);
        result = result * base + digit;
        ptr++;
    }
    
    return result;
}

// 将 10 进制整数转换为 N 进制字符串（使用指针）
void convertFromDecimal(long long num, int base, char *result) {
    if (num == 0) {
        result[0] = '0';
        result[1] = '\0';
        return;
    }
    
    char temp[100];
    char *ptr = temp;
    
    while (num > 0) {
        *ptr = digitToChar(num % base);
        num /= base;
        ptr++;
    }
    
    // 反转结果
    ptr--;
    char *resultPtr = result;
    while (ptr >= temp) {
        *resultPtr = *ptr;
        resultPtr++;
        ptr--;
    }
    *resultPtr = '\0';
}

int main(void) {
    int M, N;
    char mStr[11];
    
    scanf("%d", &M);
    scanf("%s", mStr);
    scanf("%d", &N);
    
    // 转换为 10 进制
    long long decimal = convertToDecimal(mStr, M);
    
    // 转换为 N 进制
    char result[100];
    convertFromDecimal(decimal, N, result);
    
    printf("%s\n", result);
    
    return 0;
}
