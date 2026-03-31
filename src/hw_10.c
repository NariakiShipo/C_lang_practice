#include <stdio.h>

int feed_back(int m){
    int value = 0;
    while(1)
    {
        if(m == 0 || m == 1)
            break;
        if(m % 2 == 0)
            m = m / 2;
        else
            m = (m + 1) / 2;
        value++;
    }
    return value;
}
/*
//遞迴寫法
int bin_to_dec(const char* num, int dec){
    if(!*num){
        return dec;
    }
    dec = (dec << 1) + (*num++ - '0');
    return bin_to_dec(num, dec);
    int res = 0;
}
*/
int bin_to_dec(const char* num){
    int res = 0;
    while (*num) {
        // 每往後讀一位，原本的結果就左移 1 位 (等於乘以 2)
        // 然後加上當前字元與 '0' 的差值
        res = (res << 1) + (*num++ - '0');
    }
    return res;
}
void print_dec_to_bin(int num){
    char output[4];
    for(int i = 3; i >= 0;i--){
        output[i] = '0' + num % 2;
        num /= 2;
    }
    printf("%s\n", output);
}
int main(void){
    char num[9];
    while(scanf("%8s", num) == 1){
        if (num[0] == '-' && num[1] == '1' && num[2] == '\0'){
            break;
        }
        else{
            int dec_num = bin_to_dec(num);
            //printf("%d\n", dec_num);
            int time = feed_back(dec_num);
            //printf("%d\n", time);
            print_dec_to_bin(time);
        }
    }
    
    return 0;
}