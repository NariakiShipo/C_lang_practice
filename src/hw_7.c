#include <stdio.h>

int main(void) {
    int n = -1, m = -1;
    scanf("%d", &n);
    scanf("%d", &m);

    if (n < 1 || n > 2 || m < 2 || m > 9) {
        printf("error\n");
        return 0;
    }

    if (n == 1) {
        for (int r = 1; r <= m; r++) {
            char letter = 'A' + (r - 2 + 3) % 3;   /* A/B/C 循環，r=1 時不使用 */
            for (int j = 0; j < m - r; j++) printf("#");
            printf("*");
            for (int j = 1; j < r; j++) printf("%c*", letter);
            for (int j = 0; j < m - r; j++) printf("#");
            printf("\n");
        }
    } else {
        for (int r = 1; r <= m; r++) {
            for (int d = r; d >= 1; d--) printf("%d", d);
            for (int j = 0; j < (m - r + 1) * 2; j++) printf("*");
            for (int d = 1; d <= r; d++) printf("%d", d);
            printf("\n");
        }
    }

    return 0;
}
