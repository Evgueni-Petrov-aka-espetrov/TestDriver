#pragma once

// The caller includes the checker under test to select its fixture directly.
// Do not use assert: the CI runs release builds.
#define REQUIRE(expr) do { \
    if (!(expr)) { \
        fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #expr); \
        return 1; \
    } \
} while (0)

static int CheckCase(int number, const char* text, int shouldPass) {
    testN = number - 1;
    TLabTest test = GetLabTest(testN);
    FILE* out = fopen("out.txt", "w");
    REQUIRE(out != NULL);
    REQUIRE(fputs(text, out) >= 0);
    REQUIRE(fclose(out) == 0);
    int status = test.Checker();
    REQUIRE(status == (shouldPass ? 0 : 1));
    return 0;
}

#define ACCEPT(test, answer) REQUIRE(CheckCase(test, answer, 1) == 0)
#define REJECT(test, answer) REQUIRE(CheckCase(test, answer, 0) == 0)
