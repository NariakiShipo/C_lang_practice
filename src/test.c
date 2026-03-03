#include <stdio.h>

#include <stdarg.h>

#define PI 3.14159

int getArea(int type, ...) {

    va_list args;
    int x, y;
    va_start(args, type);

    x = va_arg(args, int);

    if (type==0) {
        return PI * x * x;
    }
    else if(type == 1){
        return x * x;
    }
    else if (type==2) {
        y = va_arg(args, int);
        return x*y;
    }
    return 0;
}

int main() {

printf("%d, %d, %d", 
    getArea(0, 2),
    getArea(1,2),
    getArea(2,3,4));

return 0;
}