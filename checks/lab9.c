#include "../testlab9.c"
#include "cases.h"

int main(void) {
    ACCEPT(1, "bad vertex\n");
    REJECT(1, "bad vertex at 166\n");
    REJECT(6, "0 oo0\nno path\n");
    REJECT(6, "0 oo\nno pathz\n");
    ACCEPT(35, "0 1 2 1\n3 2 1");
    ACCEPT(35, "0 1 2 1\n3 4 1");
    REJECT(35, "0 1 2 1\n3 4 10");
    return 0;
}
