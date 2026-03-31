#include <stdio.h>
#include <stdlib.h>

// 求最大公约数
long long gcd(long long a, long long b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

// 约分分数，使用指针
void simplifyFraction(long long *numerator, long long *denominator) {
    if (*denominator < 0) {
        *numerator = -*numerator;
        *denominator = -*denominator;
    }
    
    long long g = gcd(abs(*numerator), abs(*denominator));
    *numerator /= g;
    *denominator /= g;
}

// 计算直线方程式参数
void calculateLine(int x1, int y1, int x2, int y2, 
                   long long *m_num, long long *m_den,
                   long long *b_num, long long *b_den) {
    // m = (y1 - y2) / (x1 - x2)
    int dy = y1 - y2;
    int dx = x1 - x2;
    
    *m_num = dy;
    *m_den = dx;
    simplifyFraction(m_num, m_den);
    
    // b = (x2 * y1 - x1 * y2) / (x2 - x1)
    long long bNum = (long long)x2 * y1 - (long long)x1 * y2;
    long long bDen = x2 - x1;
    
    *b_num = bNum;
    *b_den = bDen;
    simplifyFraction(b_num, b_den);
}

// 输出格式
void printLine(long long m_num, long long m_den, long long b_num, long long b_den) {
    if (m_den == 0) {
        printf("Undefined line\n");
        return;
    }
    
    printf("y = ");
    
    // 处理斜率 m
    if (m_num == 0) {
        // m = 0，只输出常数项
        if (b_num == 0) {
            printf("0\n");
        } else if (b_den == 1) {
            printf("%lld\n", b_num);
        } else {
            printf("%lld/%lld\n", b_num, b_den);
        }
    } else {
        // m != 0
        if (m_num == 1 && m_den == 1) {
            printf("x");
        } else if (m_num == -1 && m_den == 1) {
            printf("-x");
        } else if (m_den == 1) {
            printf("%lldx", m_num);
        } else {
            printf("%lld/%lldx", m_num, m_den);
        }
        
        // 处理常数项 b
        if (b_num != 0) {
            if (b_num > 0) {
                if (b_den == 1) {
                    printf(" + %lld\n", b_num);
                } else {
                    printf(" + %lld/%lld\n", b_num, b_den);
                }
            } else {
                if (b_den == 1) {
                    printf(" - %lld\n", -b_num);
                } else {
                    printf(" - %lld/%lld\n", -b_num, b_den);
                }
            }
        } else {
            printf("\n");
        }
    }
}

int main(void) {
    int n;
    scanf("%d", &n);
    
    for (int i = 0; i < n; i++) {
        int x1, y1, x2, y2;
        scanf("%d %d %d %d", &x1, &y1, &x2, &y2);
        
        long long m_num, m_den, b_num, b_den;
        calculateLine(x1, y1, x2, y2, &m_num, &m_den, &b_num, &b_den);
        
        printLine(m_num, m_den, b_num, b_den);
    }
    
    return 0;
}
