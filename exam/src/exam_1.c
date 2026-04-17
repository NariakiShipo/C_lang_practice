#include <stdio.h>
void graph_1(int m){
    char text[] = {'A','B','C'};
    for(int i = 0; i < m ;i++){
        for(int j = 0;j < m - i - 1; j++){
            printf("#");
        }
        printf("*");
        if(i > 0){
            for(int j = 0; j < i; j++){
                printf("%c*",(text[(i - 1) % 3] ));
            }
        }
        
        for(int j = 0;j < m - i - 1; j++){
            printf("#");
        }
        printf("\n");
    }
}
void graph_2(int m){
    for(int i = 0; i < m; i++){
        for(int j = m - (m - 1) + i; j >= 1; j--){
            printf("%d", j);
        }
        for(int j = 0; j < (m - i); j++){
            printf("**");
        }
        for(int j = 1; j <= (i + 1); j++){
            printf("%d", j);
        }
        printf("\n");
    }
}
int main(void){
    int n , m;
    if(scanf("%d", &n) != 1){
        printf("error\n");
        return 0;
    }
    if(scanf("%d", &m) != 1){
        printf("error\n");
        return 0;
    }
    if(n > 2 || n < 1 || m > 9 || m < 2){
        printf("error\n");
        return 0;
    }
    if(n == 1){
        graph_1(m);
    }
    else if(n == 2){
        graph_2(m);
    }
    return 0;
}