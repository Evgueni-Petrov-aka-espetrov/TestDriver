#include "../testlab-begin.c"
#include "cases.h"

int main(void) {
    ACCEPT(5, "2 \t\n");
    REJECT(5, "22\n");
    REJECT(5, "2\n3");
    REJECT(5, "");
    ACCEPT(34, "2");
    REJECT(34, "bad input");
    REJECT(34, "2 3");
    ACCEPT(35, "6");
    REJECT(35, "bad input");
    ACCEPT(39, "bad input");
    return 0;
}
