#include "../testlab2.c"
#include "cases.h"

int main(void) {
    ACCEPT(1, "241\n412");
    REJECT(1, "2410\n4120\n");
    REJECT(1, "241\n");
    ACCEPT(3, "");
    REJECT(3, "321");
    return 0;
}
