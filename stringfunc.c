#include "stringfunc.h"

static bool is_lowercase_cyrillic(int c) {
    if (c >= KOI8R_CYRILLIC_LOWERCASE_FIRST_BYTE && c <= KOI8R_CYRRILIC_LOWERCASE_END_BYTE)
        return TRUE;
    return FALSE;
}

static bool is_uppercase_cyrillic(int c) {
    if (c >= KOI8R_CYRILLIC_UPPERCASE_FIRST_BYTE && c <= KOI8R_CYRRILIC_UPPERCASE_END_BYTE)
        return TRUE;
    return FALSE;
}

static bool is_lowercase_latin(int c) {
    if (c >= ASCII_LATIN_LOWERCASE_FIRST_BYTE && c <= ASCII_LATIN_LOWERCASE_END_BYTE)
        return TRUE;
    return FALSE;
}

static bool is_uppercase_latin(int c) {
    if (c >= ASCII_LATIN_UPPERCASE_FIRST_BYTE && c <= ASCII_LATIN_UPPERCASE_END_BYTE)
        return TRUE;
    return FALSE;
}

static bool is_sym(int c) {
    if (
        is_lowercase_cyrillic(c) == TRUE || 
        is_uppercase_cyrillic(c) == TRUE ||
        is_lowercase_latin(c) == TRUE ||
        is_uppercase_latin(c) == TRUE
    )
        return TRUE;
    return FALSE;
}

static bool is_space(int c) {
    if (c == ' ' || c == '\n' || c == '\r' || c == '\t')
        return TRUE;
    return FALSE;
}

static size_t lens(char *s) {
    int i = 0;
    while (s[i] != '\0')
        ++i;
    return i;
}

static int pow_(int base, int n) {
    if (n == 0)
        return 1;
    for (; n > 1; --n)
        base *= base;
    return base;
}

static bool is_digit(int c) {
    if (c >= ASCII_DIGIT_FIRST_BYTE && c <= ASCII_DIGIT_END_BYTE)
        return TRUE;
    return FALSE;
}

static bool is_koi8r_byte_range(int b) {
    if (b < 0 || b > LEN_CHARSET_KOI8R)
        return FALSE;
    return TRUE;
}

static void put_byte_as_char(int c) {
    switch (c) {
        case 0x00: printf("NUL");   break;
        case 0x01: printf("SOH");   break;
        case 0x02: printf("STX");   break;
        case 0x03: printf("ETX");   break;
        case 0x04: printf("EOT");   break;
        case 0x05: printf("ENQ");   break;
        case 0x06: printf("ACK");   break;
        case 0x07: printf("\\a");   break;
        case 0x08: printf("\\b");   break;
        case 0x09: printf("\\t");   break;
        case 0x0A: printf("\\n");   break;
        case 0x0B: printf("\\v");   break;
        case 0x0C: printf("\\f");   break;
        case 0x0D: printf("\\r");   break;
        case 0x0E: printf("SO");    break;
        case 0x0F: printf("SI");    break;
        case 0x10: printf("DLE");   break;
        case 0x11: printf("DC1");   break;
        case 0x12: printf("DC2");   break;
        case 0x13: printf("DC3");   break;
        case 0x14: printf("DC4");   break;
        case 0x15: printf("NAK");   break;
        case 0x16: printf("SYN");   break;
        case 0x17: printf("ETB");   break;
        case 0x18: printf("CAN");   break;
        case 0x19: printf("EM");    break;
        case 0x1A: printf("SUB");   break;
        case 0x1B: printf("\\e");   break;
        case 0x1C: printf("FS");    break;
        case 0x1D: printf("GS");    break;
        case 0x1E: printf("RS");    break;
        case 0x1F: printf("US");    break;
        case 0x7F: printf("DEL");   break;
        default:   putchar(c);      break;
    }
}

// is s1 = s2?
bool s1_s2_is_eq(char *s1, char *s2) {
    int i = 0;
    while (s1[i] != '\0' && s2[i] != '\0') {
        if (s1[i] != s2[i]) 
            return FALSE;
        ++i;
    }
    if (s1[i] != s2[i])
        return FALSE;
    return TRUE;
}

// symbolic frequency 
err_t freq(void) {
    int frequency[LEN_CHARSET_KOI8R] = {0};
    int c;
    while ((c = getchar()) != EOF) {
        if (is_koi8r_byte_range(c) != TRUE)
            return E_READ;
        ++frequency[c];
    }
    // Output order: ascending numeric character code
    for (int i = 0; i < LEN_CHARSET_KOI8R; ++i) {
        if (frequency[i] > 0) {
            put_byte_as_char(i);
            printf(" %d\n", frequency[i]);
        }
    }
    return E_NO;
}

// average value of text`s words
err_t awg_words(void) {
    int c;
    int d = 0;
    int l = 0;
    int f = FALSE;
    while ((c = getchar()) != EOF) {
        if (is_koi8r_byte_range(c) != TRUE)
            return E_READ;
        if (is_sym(c)) {
            f = TRUE;
            ++l;
        } else {
            if (f == TRUE)
                ++d;
            f = FALSE;
        }
    }
    if (l == 0) {
        printf("0.000\n");
    } else
        printf("%.3f\n", (double)l/(double)d);
    return E_NO;
}

// quantity of punctuation marks
err_t q_punctuation_mark(void) {
    int q = 0;
    int c;
    while ((c = getchar()) != EOF) {
        if (is_koi8r_byte_range(c) != TRUE)
            return E_READ;
        if (is_space(c) == FALSE && is_sym(c) == FALSE) {
            ++q;
        }
    }
    printf("%d\n", q);
    return E_NO;
}

// string to integer
err_t stoi(char *s, int *num) {
    if (s[0] == '-') {
        int ten_pow = lens(s) - 2;
        for (int i = 1; s[i] != '\0'; ++i) {
            if (is_digit(s[i]) == FALSE)
                return E_PARAM;
            *num += (s[i] - '0') * pow_(10, ten_pow--);
        }
        *num*=-1;
    } else {
        int ten_pow = lens(s) - 1;
        for (int i = 0; s[i] != '\0'; ++i) {
            if (is_digit(s[i]) == FALSE)
                return E_PARAM;
            *num += (s[i] - '0') * pow_(10, ten_pow--);
        }
    }

    return E_NO;
}

// check range of road4 param
bool check_range_road4_param(int param) {
    if (param >= -(CESAR_MAX_SHIFT) && param <= CESAR_MAX_SHIFT)
        return TRUE;
    return FALSE;
}

// cesar cipher
err_t cesar(int shift) {
    int c;
    while ((c = getchar()) != EOF) {
        if (is_koi8r_byte_range(c) != TRUE)
            return E_READ;
        if (is_lowercase_cyrillic(c))
            putchar((((c - KOI8R_CYRILLIC_LOWERCASE_FIRST_BYTE) + shift) % (KOI8R_CYRRILIC_LOWERCASE_END_BYTE - KOI8R_CYRILLIC_LOWERCASE_FIRST_BYTE + 1)) + KOI8R_CYRILLIC_LOWERCASE_FIRST_BYTE);
        else if (is_uppercase_cyrillic(c))
            putchar((((c - KOI8R_CYRILLIC_UPPERCASE_FIRST_BYTE) + shift) % (KOI8R_CYRRILIC_UPPERCASE_END_BYTE - KOI8R_CYRILLIC_UPPERCASE_FIRST_BYTE + 1)) + KOI8R_CYRILLIC_UPPERCASE_FIRST_BYTE);
        else if (is_lowercase_latin(c))
            putchar((((c - ASCII_LATIN_LOWERCASE_FIRST_BYTE) + shift) % (ASCII_LATIN_LOWERCASE_END_BYTE - ASCII_LATIN_LOWERCASE_FIRST_BYTE + 1)) + ASCII_LATIN_LOWERCASE_FIRST_BYTE);
        else if (is_uppercase_latin(c))
            putchar((((c - ASCII_LATIN_UPPERCASE_FIRST_BYTE) + shift) % (ASCII_LATIN_UPPERCASE_END_BYTE - ASCII_LATIN_UPPERCASE_FIRST_BYTE + 1)) + ASCII_LATIN_UPPERCASE_FIRST_BYTE);
        else
            putchar(c);
    }  
    return E_NO;
}
