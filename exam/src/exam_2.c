#include <stdio.h>
#include <string.h>

int isInteger(char *text){
    int i = 0;
    while (text[i] != '\0' && text != NULL) {
        if(text[i] == '-')
            i++;
        if(text[i] == '0')
            return 0;
        if(text[i] >= 0 || text[i] <= '9')
            i++;
        else
            return 0;
    }
    return 1;
}

int isFloat(char *text){
    
    return 1;
}

int isVariable(char *text){
    
    return 1;
}

int main(void){
    char text[100];
    scanf("%s", text);
    if(isInteger(text)){
        printf("integer\n");
    }
    else if(isFloat(text)){
        printf("float\n");
    }
    else if (isVariable(text)) {
        printf("variable\n");
    }
    else{
        printf("string\n");
    }
    return 0;
}