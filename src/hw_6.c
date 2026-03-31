#include <stdio.h>
#include <string.h>
#include <stdlib.h>

double card_value(const char *card) {
    if (strcmp(card, "J") == 0 || strcmp(card, "Q") == 0 || strcmp(card, "K") == 0)
        return 0.5;
    if (strcmp(card, "A") == 0)
        return 1.0;
    return atof(card);
}

void print_score(double score) {
    if (score == (int)score)
        printf("%d\n", (int)score);
    else
        printf("%.1f\n", score);
}

int main(void) {
    char card[5];
    double x_score = 0.0, y_score = 0.0;

    for (int i = 0; i < 3; i++) {
        scanf("%4s", card);
        x_score += card_value(card);
    }
    for (int i = 0; i < 3; i++) {
        scanf("%4s", card);
        y_score += card_value(card);
    }

    if (x_score > 10.5) x_score = 0;
    if (y_score > 10.5) y_score = 0;

    print_score(x_score);
    print_score(y_score);

    if (x_score > y_score)
        printf("X Win\n");
    else if (y_score > x_score)
        printf("Y Win\n");
    else
        printf("Tie\n");

    return 0;
}
