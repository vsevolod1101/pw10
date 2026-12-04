#include <stdlib.h>
#include <stdio.h>

#define HINT "/main <маршрут> [параметр] < input > output"
#define ROAD1 "1"
#define ROAD2 "2/1"
#define ROAD3 "3/4"
#define ROAD4 "4/7"
#define LEN_CHARSET_KOI8R 256
#define KOI8R_CYRILLIC_LOWERCASE_FIRST_BYTE 192
#define KOI8R_CYRRILIC_LOWERCASE_END_BYTE 223
#define KOI8R_CYRILLIC_UPPERCASE_FIRST_BYTE 224
#define KOI8R_CYRRILIC_UPPERCASE_END_BYTE 255
#define ASCII_DIGIT_FIRST_BYTE 48
#define ASCII_DIGIT_END_BYTE 57
#define ASCII_LATIN_UPPERCASE_FIRST_BYTE 65
#define ASCII_LATIN_UPPERCASE_END_BYTE 90
#define ASCII_LATIN_LOWERCASE_FIRST_BYTE 97
#define ASCII_LATIN_LOWERCASE_END_BYTE 122
#define ASCII_DIGIT_FIRST_BYTE 48
#define ASCII_DIGIT_END_BYTE 57
#define CESAR_MAX_SHIFT 31

typedef enum Error {
    E_NO,
    E_READ,
    E_ARG,
    E_PARAM,
    E_ROAD
} err_t;

typedef enum Boolean {
    FALSE,
    TRUE
} bool;

enum Arg {
    ARG_ROAD = 1,
    ARG_PARAM
};

bool s1_s2_is_eq(char *s1, char *s2);
bool check_range_road4_param(int param);
err_t freq(void);
err_t awg_words(void);
err_t q_punctuation_mark(void);
err_t cesar(int shift);
err_t stoi(char *s, int *num);
