#include <stdio.h>

int is_valid(int num0,int num1, char e1, char e2){
    int valid = 1;
    if(num0 < 0 || num0 > 63){
        printf("S0 ERROR\n");
        valid = 0;
    }
    if(num1 < 0 || num1 > 63){
        printf("S1 ERROR\n");
        valid = 0;
    }
    if (e1 > 102 || e1 < 97){
        printf("e1 ERROR\n");
        valid = 0;
    }

    if (e2 > 102 || e2 < 97){
        printf("e2 ERROR\n");
        valid = 0;
    } 
    return valid;
}

int get_value(char text){
    int value = text - 'a';
    return 1 << value;
}
int main(){
    int s0,s1,s2;
    char e1,e2;
    int num_e1,num_e2;
    scanf("%d", &s0);
    getchar();
    scanf("%d", &s1);
    getchar();
    scanf("%c", &e1);
    getchar();
    scanf("%c", &e2);
    if(is_valid(s0, s1, e1, e2) != 0){
        num_e1 = get_value(e1);
        num_e2 = get_value(e2);
        s2 = num_e1 | s1;
        if ((num_e2 & s2) != 0){
            printf("Y\n");
        }
        else{
            printf("N\n");
        }

        if ((s2 & s0) != s2){
            printf("N\n");
        }
        else{
            printf("Y\n");
        }
        printf("%d\n", s0 & s2);
        printf("%d\n", s0 | s2);
        printf("%d\n", s0 & ~s2);
        //printf("%d, %d", num_e1,num_e2);
    }
    
    return 0;
}

// AI Suggest
/*
#include <stdio.h>

int is_valid(int s0, int s1, char e1, char e2) {
    int valid = 1;

    if (s0 < 0 || s0 > 63) {
        printf("S0 ERROR\n");
        valid = 0;
    }

    if (s1 < 0 || s1 > 63) {
        printf("S1 ERROR\n");
        valid = 0;
    }

    if (e1 < 'a' || e1 > 'f') {
        printf("e1 ERROR\n");
        valid = 0;
    }

    if (e2 < 'a' || e2 > 'f') {
        printf("e2 ERROR\n");
        valid = 0;
    }

    return valid;
}

int element_to_bit(char element) {
    return 1 << (element - 'a');
}

int main() {
    int s0, s1, s2;
    char e1, e2;
    int e1_bit, e2_bit;

    scanf("%d", &s0);
    scanf("%d", &s1);
    scanf(" %c", &e1);
    scanf(" %c", &e2);

    if (is_valid(s0, s1, e1, e2)) {
        e1_bit = element_to_bit(e1);
        e2_bit = element_to_bit(e2);
        s2 = s1 | e1_bit;

        if ((s2 & e2_bit) != 0) {
            printf("Y\n");
        } else {
            printf("N\n");
        }

        if ((s2 & s0) == s2) {
            printf("Y\n");
        } else {
            printf("N\n");
        }

        printf("%d\n", s0 & s2);
        printf("%d\n", s0 | s2);
        printf("%d\n", s0 & ~s2);
    }

    return 0;
}
*/