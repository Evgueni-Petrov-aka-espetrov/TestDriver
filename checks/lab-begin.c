#include "../testlab-begin.c"
#include "cases.h"

int main(void) {
    ACCEPT(5, "2 \t\n");
    REJECT(5, "22\n");
    REJECT(5, "2\n3");
    REJECT(5, "");
    ACCEPT(34, "bad input");
    REJECT(34, "2");
    return 0;
}
