#include "../testlab-ray.c"
#include "cases.h"

int main(void) {
    unsigned char grid[] = {1, 0, 0, 1};
    REQUIRE(!InHole(1, 1, grid, 2, 2));
    REQUIRE(InHole(2, 1, grid, 2, 2));
    REQUIRE(InHole(3, 3, grid, 2, 2));
    REQUIRE(!InHole(4, 4, grid, 2, 2));
    REQUIRE(!InHole(5, 2, grid, 2, 2));
    REQUIRE(!InHole(7, 2, grid, 2, 2));
    REQUIRE(InHole(7, 7, grid, 2, 2));
    REQUIRE(!InHole(-1, 2, grid, 2, 2));
    REQUIRE(!InHole(12, 2, grid, 2, 2));
    REJECT(1, "INSIDE\n");
    for (int shape = 0; shape < 2; ++shape) {
        REQUIRE(FeedLarge(shape) == 0);
        // Keep 3999 correct lines and flip just the last answer.
        FILE* out = fopen("out.txt", "w");
        REQUIRE(out != NULL);
        for (int i = 0; i < QueryCount - 1; ++i) {
            REQUIRE(fprintf(out, "%s\n", expected[i]) > 0);
        }
        REQUIRE(fputs(*expected[QueryCount - 1] == 'I' ? "OUT\n" : "IN\n", out) >= 0);
        REQUIRE(fclose(out) == 0);
        REQUIRE(CheckLarge() == 1);
    }
    return 0;
}
