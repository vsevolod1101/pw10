#include <stdio.h>
#include "stringfunc.h"

int main (int args, char *argv[]) {
    if (args == 1) {
        printf(HINT);
        return E_ARG;
    }
    if (s_is_eq(argv[ARG_ROAD], ROAD1)) {
        if (args != 2) {
            printf(HINT);
            return E_ARG;
        }
    }
    else if (s_is_eq(argv[ARG_ROAD], ROAD2)) {
        if (args != 2) {
            printf(HINT);
            return E_ARG;
        }

    } else if (s_is_eq(argv[ARG_ROAD], ROAD3))
        if (args != 2) {
            printf(HINT);
            return E_ARG;
        }
    
    else if (s_is_eq(argv[ARG_ROAD], ROAD4)) {
        if (args != 3) {
            printf(HINT);
            return E_ARG;
        }
        int num = 0;
        if (stoi(argv[ARG_ROAD], &num) != E_NO)
            return E_PARAM;
        if (check_range_road4_param(num) == FALSE)
            return E_PARAM;
        
    } else
        return E_ROAD;
    return E_NO;
}
