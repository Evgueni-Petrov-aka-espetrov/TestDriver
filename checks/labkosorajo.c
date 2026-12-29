#include "../testlabkosorajo.c"
#include "cases.h"

int main(void) {
    ACCEPT(4, "3\n1\n2\n3\n");
    ACCEPT(4, "3\n3\n2\n1");
    REJECT(4, "3\n3 2 1\n");
    REJECT(4, "3\n3\n2\n2\n");
    ACCEPT(14, "2\n2 3 4\n1");
    REJECT(14, "2\n1 2\n3 4\n");
    REJECT(14, "2\n1\n2 4 3\n");
    REJECT(14, "2\n1\n2 3\n");
    REJECT(14, "2\n1\n2 3 4 5\n");
    REJECT(14, "2\n1\n2 3 4\n1");
    return 0;
}
