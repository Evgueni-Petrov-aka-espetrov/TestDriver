#include "../testlab4.c"
#include "cases.h"

int main(void) {
    ACCEPT(3, "4");
    REJECT(3, "40");
    for (int i = 0; i < GetTestCount(); ++i) {
        const char* expr = testInOut[i].in;
        int n = 0;
        REQUIRE(sscanf(expr, "%d", &n) == 1);
        for (int j = 0; j <= n; ++j) {
            expr = strchr(expr, '\n');
            REQUIRE(expr != NULL);
            ++expr;
        }
        REQUIRE(strcspn(expr, "\r\n") <= 1000);
    }
    return 0;
}
