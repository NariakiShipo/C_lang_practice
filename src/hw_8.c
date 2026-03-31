#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
	TYPE_INTEGER,
	TYPE_PROPER_FRACTION,
	TYPE_IMPROPER_FRACTION,
	TYPE_MIXED_FRACTION,
	TYPE_FLOAT,
	TYPE_VARIABLE,
	TYPE_STRING
} InputType;

static int is_all_digits(const char *s, int start, int end) {
	int i;

	if (start > end) {
		return 0;
	}
	for (i = start; i <= end; i++) {
		if (!isdigit((unsigned char)s[i])) {
			return 0;
		}
	}
	return 1;
}

static int is_valid_unsigned_integer_token(const char *s, int start, int end, int allow_zero) {
	if (!is_all_digits(s, start, end)) {
		return 0;
	}
	if (s[start] == '0' && start != end) {
		return 0;
	}
	if (!allow_zero && start == end && s[start] == '0') {
		return 0;
	}
	return 1;
}

static int is_valid_integer(const char *s) {
	int len = (int)strlen(s);
	int pos = 0;

	if (len < 1 || len > 50) {
		return 0;
	}
	if (s[pos] == '-') {
		pos++;
	}
	if (pos >= len) {
		return 0;
	}
	if (!is_all_digits(s, pos, len - 1)) {
		return 0;
	}
	if (s[pos] == '0' && pos != len - 1) {
		return 0;
	}
	return 1;
}

static int parse_fraction_parts(const char *s, int *out_num_start, int *out_num_end, int *out_den_start, int *out_den_end, int *out_has_negative) {
	int len = (int)strlen(s);
	int slash_count = 0;
	int slash_pos = -1;
	int i;
	int num_start = 0;

	*out_has_negative = 0;
	if (len < 1 || len > 10) {
		return 0;
	}

	if (s[0] == '-') {
		*out_has_negative = 1;
		num_start = 1;
	}

	if (num_start >= len) {
		return 0;
	}

	for (i = num_start; i < len; i++) {
		if (s[i] == '/') {
			slash_count++;
			slash_pos = i;
		}
	}

	if (slash_count != 1) {
		return 0;
	}
	if (slash_pos == num_start || slash_pos == len - 1) {
		return 0;
	}

	*out_num_start = num_start;
	*out_num_end = slash_pos - 1;
	*out_den_start = slash_pos + 1;
	*out_den_end = len - 1;
	return 1;
}

static int classify_simple_fraction(const char *s) {
	int num_start, num_end, den_start, den_end;
	int has_negative;
	long long numerator;
	long long denominator;
	long long abs_numerator;

	if (!parse_fraction_parts(s, &num_start, &num_end, &den_start, &den_end, &has_negative)) {
		return 0;
	}
	if (!is_valid_unsigned_integer_token(s, num_start, num_end, 0)) {
		return 0;
	}
	if (!is_valid_unsigned_integer_token(s, den_start, den_end, 0)) {
		return 0;
	}

	numerator = atoll(s + num_start);
	denominator = atoll(s + den_start);
	if (denominator == 0 || numerator == 0) {
		return 0;
	}
	abs_numerator = numerator;
	if (has_negative) {
		abs_numerator = -abs_numerator;
	}
	if (abs_numerator < 0) {
		abs_numerator = -abs_numerator;
	}

	if (abs_numerator < denominator) {
		return TYPE_PROPER_FRACTION;
	}
	return TYPE_IMPROPER_FRACTION;
}

static int is_valid_float(const char *s) {
	int len = (int)strlen(s);
	int dot_count = 0;
	int dot_pos = -1;
	int pos = 0;
	int i;

	if (len < 3 || len > 50) {
		return 0;
	}
	if (s[pos] == '-') {
		pos++;
	}
	if (pos >= len) {
		return 0;
	}

	for (i = pos; i < len; i++) {
		if (s[i] == '.') {
			dot_count++;
			dot_pos = i;
		} else if (!isdigit((unsigned char)s[i])) {
			return 0;
		}
	}

	if (dot_count != 1) {
		return 0;
	}
	if (dot_pos == pos || dot_pos == len - 1) {
		return 0;
	}
	if (!is_all_digits(s, pos, dot_pos - 1) || !is_all_digits(s, dot_pos + 1, len - 1)) {
		return 0;
	}
	if (s[pos] == '0' && dot_pos - pos > 1) {
		return 0;
	}
	return 1;
}

static int is_valid_variable(const char *s) {
	int len = (int)strlen(s);
	int i;

	if (len < 1 || len > 10) {
		return 0;
	}
	if (!(isalpha((unsigned char)s[0]) || s[0] == '_')) {
		return 0;
	}
	for (i = 1; i < len; i++) {
		if (!(isalnum((unsigned char)s[i]) || s[i] == '_')) {
			return 0;
		}
	}
	return 1;
}

static int is_valid_mixed_fraction(const char *s) {
	int len = (int)strlen(s);
	int i;
	int space_count = 0;
	int space_pos = -1;
	int int_start = 0;
	int int_end;
	int num_start;
	int slash_pos = -1;
	int slash_count = 0;
	int num_end;
	int den_start;
	int den_end;
	int frac_type;

	if (len < 1 || len > 10) {
		return 0;
	}

	for (i = 0; i < len; i++) {
		if (s[i] == ' ') {
			space_count++;
			space_pos = i;
		}
	}
	if (space_count != 1) {
		return 0;
	}
	if (space_pos == 0 || space_pos == len - 1) {
		return 0;
	}

	if (s[0] == '-') {
		int_start = 1;
	}
	int_end = space_pos - 1;
	if (int_start > int_end) {
		return 0;
	}
	if (!is_valid_unsigned_integer_token(s, int_start, int_end, 1)) {
		return 0;
	}

	num_start = space_pos + 1;
	for (i = num_start; i < len; i++) {
		if (s[i] == '/') {
			slash_count++;
			slash_pos = i;
		}
	}
	if (slash_count != 1) {
		return 0;
	}
	if (slash_pos == num_start || slash_pos == len - 1) {
		return 0;
	}

	num_end = slash_pos - 1;
	den_start = slash_pos + 1;
	den_end = len - 1;

	if (!is_valid_unsigned_integer_token(s, num_start, num_end, 0)) {
		return 0;
	}
	if (!is_valid_unsigned_integer_token(s, den_start, den_end, 0)) {
		return 0;
	}

	frac_type = classify_simple_fraction(s + num_start);
	if (frac_type != TYPE_PROPER_FRACTION) {
		return 0;
	}
	return 1;
}

static InputType classify_input(const char *s) {
	int frac_type;
	int len = (int)strlen(s);

	if (len < 1 || len > 50) {
		return TYPE_STRING;
	}

	if (is_valid_integer(s)) {
		return TYPE_INTEGER;
	}

	if (is_valid_mixed_fraction(s)) {
		return TYPE_MIXED_FRACTION;
	}

	frac_type = classify_simple_fraction(s);
	if (frac_type == TYPE_PROPER_FRACTION) {
		return TYPE_PROPER_FRACTION;
	}
	if (frac_type == TYPE_IMPROPER_FRACTION) {
		return TYPE_IMPROPER_FRACTION;
	}

	if (is_valid_float(s)) {
		return TYPE_FLOAT;
	}

	if (is_valid_variable(s)) {
		return TYPE_VARIABLE;
	}

	return TYPE_STRING;
}

int main(void) {
	int n;
	int i;
	char line[256];

	if (scanf("%d", &n) != 1) {
		return 0;
	}
	getchar();

	for (i = 0; i < n; i++) {
		InputType type;
		size_t len;

		if (fgets(line, sizeof(line), stdin) == NULL) {
			break;
		}

		len = strlen(line);
		if (len > 0 && line[len - 1] == '\n') {
			line[len - 1] = '\0';
		}

		type = classify_input(line);
		if (type == TYPE_INTEGER) {
			printf("integer\n");
		} else if (type == TYPE_PROPER_FRACTION) {
			printf("proper fraction\n");
		} else if (type == TYPE_IMPROPER_FRACTION) {
			printf("improper fraction\n");
		} else if (type == TYPE_MIXED_FRACTION) {
			printf("mixed fraction\n");
		} else if (type == TYPE_FLOAT) {
			printf("float\n");
		} else if (type == TYPE_VARIABLE) {
			printf("variable\n");
		} else {
			printf("string\n");
		}
	}

	return 0;
}
