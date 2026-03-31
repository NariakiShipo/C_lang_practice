#include <stdio.h>
#include <string.h>
#include <ctype.h>

void reverseString(char *str) {
    int len = strlen(str);
    int start = 0, end = len - 1;
    
    while (start < end) {
        char temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}

int isValidChar(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}

int isValidString(char *str) {
    // Remove trailing newline
    int len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
        len--;
    }
    
    if (len == 0) return 0;
    
    // Check first and last characters
    if (!isValidChar(str[0]) || !isValidChar(str[len - 1])) {
        return 0;
    }
    return 1;
}

int getLengthWithoutSpaces(char *str) {
    int count = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] != ' ') {
            count++;
        }
    }
    return count;
}

int main(void) {
    char str1[1001], str2[1001];
    
    // Read two strings with spaces
    if (fgets(str1, sizeof(str1), stdin) == NULL) {
        return 1;
    }
    if (fgets(str2, sizeof(str2), stdin) == NULL) {
        return 1;
    }
    
    // Validate both strings
    if (!isValidString(str1) || !isValidString(str2)) {
        printf("Error\n");
        return 0;
    }
    
    // Create reversed versions
    char rev1[1001], rev2[1001];
    strcpy(rev1, str1);
    strcpy(rev2, str2);
    
    reverseString(rev1);
    reverseString(rev2);
    
    // Output reversed strings
    printf("%s\n", rev1);
    printf("%s\n", rev2);
    
    // Calculate lengths without spaces and find the longer one
    int len1 = getLengthWithoutSpaces(str1);
    int len2 = getLengthWithoutSpaces(str2);
    
    if (len1 > len2) {
        printf("%s\n", str1);
    } else if (len2 > len1) {
        printf("%s\n", str2);
    } else {
        printf("%s\n", str1);
    }
    
    return 0;
}
