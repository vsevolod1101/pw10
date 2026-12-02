#include "stringfunc.h"

bool is_sym(char x) {
    switch (x) {
        case 'а': case 'б': case 'в': case 'г': case 'д':
        case 'е': case 'ё': case 'ж': case 'з': case 'и':
        case 'й': case 'к': case 'л': case 'м': case 'н':
        case 'о': case 'п': case 'р': case 'с': case 'т':
        case 'у': case 'ф': case 'х': case 'ц': case 'ч':
        case 'ш': case 'щ': case 'ъ': case 'ы': case 'ь':
        case 'э': case 'ю': case 'я':

        case 'А': case 'Б': case 'В': case 'Г': case 'Д':
        case 'Е': case 'Ё': case 'Ж': case 'З': case 'И':
        case 'Й': case 'К': case 'Л': case 'М': case 'Н':
        case 'О': case 'П': case 'Р': case 'С': case 'Т':
        case 'У': case 'Ф': case 'Х': case 'Ц': case 'Ч':
        case 'Ш': case 'Щ': case 'Ъ': case 'Ы': case 'Ь':
        case 'Э': case 'Ю': case 'Я':

        case '0': case '1': case '2': case '3': case '4':
        case '5': case '6': case '7': case '8': case '9':
            return TRUE;
    }
    return FALSE;
}

bool is_digit(char x) {
    switch (x) {
        case '0': case '1': case '2': case '3': case '4':
        case '5': case '6': case '7': case '8': case '9':
            return TRUE;
    }
    return FALSE;
}

bool s_is_eq(char *arr1, char *arr2) {
    int i = 0;
    while (arr1[i] != '\0' && arr2[i] != '\0') {
        if (arr1[i] != arr2[i]) 
            return FALSE;
        ++i;
    }
    if (arr1[i] != arr2[i])
        return FALSE;
    return TRUE;
}

size_t lens(char *s) {
    int i = 0;
    while (s[i] != '\0')
        ++i;
    return i;
}

err_t stoi(char *s, int *num) {
    int ten_pow = lens(s) - 1;
    for (int i = 0; s[i] != '\0'; ++i) {
        if (is_digit(s[i]) == FALSE)
            return E_PARAM;
        *num += (s[i] - '0') * pow(10, ten_pow--);
    }
    return E_NO;
}

int pow(int base, int n) {
    for (; n != 1; --n)
        base * base;
    return base;
}

bool check_range_road4_param(int param) {
    return param > -(LEN_CHARSET) && param < LEN_CHARSET;
}

int freq()