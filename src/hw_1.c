#include <stdio.h>
#include <math.h>

int main(){
    int a, b, c;
    scanf("%d",&a);
    getchar();
    scanf("%d",&b);
    getchar();
    scanf("%d",&c);
    // formula:  ((-b)+-sqrt(b*b-4*a*c))/(2*a)
    int solution = b * b - 4 * a * c;
    if (solution > 0){
        double x1 =  ((-b)+sqrt(solution))/(2 * a);
        double x2 =  ((-b)-sqrt(solution))/(2 * a);
        printf("%.1f\n%.1f",x1, x2);
    }
    else if(solution == 0){
        double x1 =  ((-b)+sqrt(solution))/(2 * a);
        printf("%.1f\n",x1);
    }
    else{
        double real_num = (-b) / (2.0 * a);
        //fabs return non negetive double num;
        double imag_num = fabs(sqrt(- solution) / (2.0 * a));
        
        printf("%.1f%+.1fi\n",real_num, imag_num);
        printf("%.1f%+.1fi\n",real_num, -imag_num);
    }
    return 0;
}