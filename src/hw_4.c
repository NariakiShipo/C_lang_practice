#include <stdio.h>

int getBMI(int w,int h){
    double height =  h / 100.0; 
    double bmi = w / (height * height);
    int decimal_num = ((int)(bmi * 10)) % 10;
    if (decimal_num > 5){
        bmi += 1;
    }
    else if(decimal_num < 5){
        
    }
    else {
        if ( ((int) bmi % 2) != 1){
            bmi += 1;
        }
    }
    return (int)bmi;
}
int main(){
    int w,h;
    scanf("%d",&w);
    getchar();
    scanf("%d", &h);
    if( w < 20 || w > 100 || h < 100 || h > 200){
        printf("ERROR\n");
    }
    else{
        int bmi = getBMI( w, h);
        printf("%d\n", bmi);
        if ( bmi < 18){
            printf("too low\n");
        }
        else if ( bmi > 24){
            printf("too high\n");
        }
    }
   
    return 0;
}

// AI Suggest
// #include <stdio.h>

// int getBMI(int w, int h) {
//     long long numerator = (long long)w * 100000;
//     long long denominator = (long long)h * h;

//     long long scaled = numerator / denominator;
//     int integer_part = (int)(scaled / 10);
//     int first_decimal = (int)(scaled % 10);

//     if (first_decimal >= 6) {
//         return integer_part + 1;
//     }

//     if (first_decimal <= 4) {
//         return integer_part;
//     }

//     if (integer_part % 2 == 0) {
//         return integer_part + 1;
//     }

//     return integer_part;
// }

// int main() {
//     int w, h;

//     if (scanf("%d%d", &w, &h) != 2) {
//         return 0;
//     }

//     if (w < 20 || w > 100 || h < 100 || h > 200) {
//         printf("ERROR\n");
//     } else {
//         int bmi = getBMI(w, h);
//         printf("%d\n", bmi);

//         if (bmi < 18) {
//             printf("too low\n");
//         } else if (bmi > 24) {
//             printf("too high\n");
//         }
//     }

//     return 0;
// }