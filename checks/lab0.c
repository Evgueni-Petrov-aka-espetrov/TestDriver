#include "../testlab0.c"
#include "cases.h"

int main(void) {
    ACCEPT(1, "111.01");
    ACCEPT(1, "111.010000000000\n");
    ACCEPT(26, "0");
    ACCEPT(29, "1.0");
    REJECT(29, "10.0");
    REJECT(29, "1.0000000000001");
    REJECT(29, "1\n0");
    REJECT(3, "bad input.0");
    return 0;
}
