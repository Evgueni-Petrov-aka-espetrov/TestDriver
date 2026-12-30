#include "../testlab4.c"
#include "cases.h"

int main(void) {
    ACCEPT(3, "4");
    REJECT(3, "40");
    for (int i = 0; i < GetTestCount(); ++i) {
        const char* expr = testInOut[i].in;
        int n = 0;
        REQUIRE(sscanf(expr, "%d", &n) == 1);
        REQUIRE(n >= 0 && n <= 50);
        // Only the expression occupies a separate line. Skip N and 3 fields per operator.
        const char* spaces = " \t\r\n\v\f";
        for (int j = 0; j < 1 + 3 * n; ++j) {
            expr += strspn(expr, spaces);
            REQUIRE(*expr != '\0');
            expr += strcspn(expr, spaces);
        }
        expr = strchr(expr, '\n');
        REQUIRE(expr != NULL);
        ++expr;
        size_t length = strcspn(expr, "\r\n");
        REQUIRE(length <= 1000);
        if (i == 49) {
            REQUIRE(length == 1000);
        }
    }
    return 0;
}
