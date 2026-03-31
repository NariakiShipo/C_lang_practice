#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef long long ll;

typedef struct {
    ll num;
    ll den;
} Fraction;

static ll absll(ll x) {
    return (x < 0) ? -x : x;
}

static ll gcdll(ll a, ll b) {
    a = absll(a);
    b = absll(b);
    while (b != 0) {
        ll t = a % b;
        a = b;
        b = t;
    }
    return (a == 0) ? 1 : a;
}

static void normalize(Fraction *f) {
    if (f->den < 0) {
        f->den = -f->den;
        f->num = -f->num;
    }
    ll g = gcdll(f->num, f->den);
    f->num /= g;
    f->den /= g;
}

static void trim_newline(char *s) {
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[--len] = '\0';
    }
}

static char *skip_space(char *s) {
    while (*s && isspace((unsigned char)*s)) {
        s++;
    }
    return s;
}

static void rtrim_space(char *s) {
    size_t len = strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1])) {
        s[--len] = '\0';
    }
}

static int parse_fraction(char *raw, Fraction *out) {
    ll a, b, c;
    char extra;
    char *s = skip_space(raw);

    rtrim_space(s);
    if (*s == '\0') {
        return 0;
    }

    if (strchr(s, '(') != NULL) {
        if (sscanf(s, "%lld(%lld/%lld)%c", &a, &b, &c, &extra) != 3) {
            return 0;
        }
        if (c == 0) {
            return 0;
        }

        ll sign = 1;
        if (a < 0 || (a == 0 && b < 0)) {
            sign = -1;
        }

        out->den = absll(c);
        out->num = sign * (absll(a) * out->den + absll(b));
        normalize(out);
        return 1;
    }

    if (strchr(s, '/') != NULL) {
        if (sscanf(s, "%lld/%lld%c", &a, &b, &extra) != 2) {
            return 0;
        }
        if (b == 0) {
            return 0;
        }

        out->num = a;
        out->den = b;
        normalize(out);
        return 1;
    }

    if (sscanf(s, "%lld%c", &a, &extra) != 1) {
        return 0;
    }

    out->num = a;
    out->den = 1;
    return 1;
}

static int calculate(Fraction x, char op, Fraction y, Fraction *out) {
    if (x.den == 0 || y.den == 0) {
        return 0;
    }

    if (op == '+') {
        out->num = x.num * y.den + y.num * x.den;
        out->den = x.den * y.den;
    } else if (op == '-') {
        out->num = x.num * y.den - y.num * x.den;
        out->den = x.den * y.den;
    } else if (op == '*') {
        out->num = x.num * y.num;
        out->den = x.den * y.den;
    } else if (op == '/') {
        if (y.num == 0) {
            return 0;
        }
        out->num = x.num * y.den;
        out->den = x.den * y.num;
    } else {
        return 0;
    }

    if (out->den == 0) {
        return 0;
    }

    normalize(out);
    return 1;
}

static void print_fraction(Fraction f) {
    normalize(&f);

    if (f.num == 0) {
        printf("0\n");
        return;
    }

    ll abs_num = absll(f.num);

    if (abs_num >= f.den) {
        ll whole = f.num / f.den;
        ll rem = absll(f.num % f.den);

        if (rem == 0) {
            printf("%lld\n", whole);
        } else {
            printf("%lld(%lld/%lld)\n", whole, rem, f.den);
        }
    } else {
        printf("%lld/%lld\n", f.num, f.den);
    }
}

int main(void) {
    char line1[256], line2[256], line3[256], line4[256];

    while (fgets(line1, sizeof(line1), stdin) != NULL) {
        Fraction a, b, ans;
        char *op_ptr;
        char *cont_ptr;
        char op;
        int ok1, ok2, ok3;

        if (fgets(line2, sizeof(line2), stdin) == NULL) {
            break;
        }
        if (fgets(line3, sizeof(line3), stdin) == NULL) {
            break;
        }
        if (fgets(line4, sizeof(line4), stdin) == NULL) {
            break;
        }

        trim_newline(line1);
        trim_newline(line2);
        trim_newline(line3);
        trim_newline(line4);

        ok1 = parse_fraction(line1, &a);
        ok2 = parse_fraction(line3, &b);

        op_ptr = skip_space(line2);
        op = *op_ptr;

        ok3 = calculate(a, op, b, &ans);

        if (!ok1 || !ok2 || !ok3) {
            printf("error\n");
        } else {
            print_fraction(ans);
        }

        cont_ptr = skip_space(line4);
        if (*cont_ptr == 'n' || *cont_ptr == 'N') {
            break;
        }
    }

    return 0;
}
