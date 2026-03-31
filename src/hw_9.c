#include <stdio.h>

void gray_code(int n, int k){
    if (n == 1) {
        putchar('0' + k);
        return;
    }

    int half = 1 << (n - 1);
    if (k < half) {
        putchar('0');
        gray_code(n - 1, k);
    } else {
        putchar('1');
        gray_code(n - 1, (1 << n) - 1 - k);
    }
}

int main(void){
    int n, k;
    while(1){
        if (scanf("%d", &n) != 1) {
            break;
        }
        if(n == -1){
            break;
        }
        if (scanf("%d", &k) != 1) {
            break;
        }
        gray_code(n, k);
        putchar('\n');
    }
    return 0;
}
