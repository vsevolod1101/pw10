/* ENCODING: KOI8-R */
#include "stringfunc.h"

int main (int argc, char *argv[]) {
    if (argc == 1) {
        puts(HINT);
        return E_ARG;
    }
    if (s1_s2_is_eq(argv[ARG_ROAD], ROAD1)) {
        if (argc != 2) {
            puts(HINT);
            return E_ARG;
        }
        if (freq() != E_NO) {
            fprintf(stderr, "E_READ\n");
            return E_READ;
        }
    }
    else if (s1_s2_is_eq(argv[ARG_ROAD], ROAD2)) {
        if (argc != 2) {
            puts(HINT);
            return E_ARG;
        }
        if (awg_words() != E_NO) {
            fprintf(stderr, "E_READ\n");
            return E_READ;
        }
    } else if (s1_s2_is_eq(argv[ARG_ROAD], ROAD3)) {
        if (argc != 2) {
            puts(HINT);
            return E_ARG;
        }
        if (q_punctuation_mark() != E_NO) {
            fprintf(stderr, "E_READ\n");
            return E_READ;
        }
    } else if (s1_s2_is_eq(argv[ARG_ROAD], ROAD4)) {
        if (argc != 3) {
            puts(HINT);
            return E_ARG;
        }
        int shift = 0;
        if (stoi(argv[ARG_PARAM], &shift) != E_NO) {
            fprintf(stderr, "E_PARAM\n");
            return E_PARAM;
        }
        if (check_range_road4_param(shift) == FALSE) {
            fprintf(stderr, "E_PARAM1\n");
            return E_PARAM;
        }
        if (cesar(shift) != E_NO) {
            fprintf(stderr, "E_READ\n");
            return E_READ;
        }
    } else {
        fprintf(stderr, "E_ROAD\n");
        return E_ROAD;
    }
    return E_NO;
}
