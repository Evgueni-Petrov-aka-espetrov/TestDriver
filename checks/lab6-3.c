#include "../testlab6-3.c"
#include "cases.h"

int main(void) {
    REQUIRE(GetTestTimeout() == 3000);
    ACCEPT(6, "likely like\n4\n");
    REJECT(6, "xxxx likely\n4\n");
    REJECT(6, "like like\n4\n");
    REJECT(6, "like likely\n40\n");
    REJECT(9, "aa aa\n1\n");
    return 0;
}
