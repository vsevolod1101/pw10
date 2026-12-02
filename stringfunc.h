#include <stdlib.h>

#define HINT "/main <маршрут> [параметр] < input > output"
#define ROAD1 "1"
#define ROAD2 "2/1"
#define ROAD3 "3/4"
#define ROAD4 "4/7"
#define LCCA "абвгдеёжзийклмнопрстуфхцчшщъыьэюя"
#define UCCA "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"
#define LEN_CHARSET 33
#define CHARSET "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯабвгдеёжзийклмнопрстуфхцчшщъыьэюя0123456789\n\t ;,."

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

bool s_is_eq(char *arr1, char *arr2);
bool is_digit(char x);
bool is_sym(char x);
err_t stoi(char *s, int *num);
size_t lens(char *s);