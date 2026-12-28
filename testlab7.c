#include "testLab.h"
#include <stdio.h>
#include <string.h>

enum testConst {
    N_MAX = 4096,
    M_MAX = N_MAX * (N_MAX - 1) / 2,
};

enum GraphType {
    Explicit, Ascending, Descending, Permuted, Cyclic
};

static int testN = 0;

static const struct {
    int N, M;
    struct { int a, b; } G[28];
    const char *msg;
    enum GraphType graph;
} testInOut[] = {
        {3, 2, {{1, 2}, {1, 3}}, NULL},
        {3, 3, {{1, 2}, {2, 3}, {3, 1}}, "impossible to sort"}, // 123
        {4, -1, {{0}}, "bad number of lines"},
        {5, 6, {{2, 1}, {3, 2}, {5, 3}, {4, 5}, {5, 2}, {4, 1}}, NULL},
        {2, 1, {{2, 1}}, NULL},
        {9, 23, {{1, 8}, {5, 3}, {2, 4}, {3, 6}, {3, 8}, {7, 5}, {6, 1}, {4, 7}, {1, 2}, {1, 5}, {6, 4}, {5, 8}, {7, 1}, {3, 7}, {3, 2}, {8, 9}, {2, 7}, {8, 7}, {4, 9}, {1, 9}, {4, 8}, {2, 5}, {5, 9}}, "impossible to sort"},
        {4, 1, {{2, 3}}, NULL},
        {4, 3, {{3, 4}, {4, 1}, {1, 3}}, "impossible to sort"},
        {8, 12, {{6, 7}, {2, 7}, {8, 7}, {5, 8}, {2, 6}, {6, 1}, {6, 4}, {1, 4}, {1, 7}, {6, 5}, {8, 2}, {7, 4}}, "impossible to sort"},
        {8, 13, {{3, 1}, {7, 4}, {8, 6}, {6, 3}, {5, 7}, {3, 7}, {7, 6}, {2, 3}, {8, 3}, {8, 2}, {4, 5}, {5, 2}, {5, 1}}, "impossible to sort"},
        {6, 10, {{5, 4}, {2, 4}, {6, 1}, {5, 2}, {6, 4}, {2, 1}, {5, 6}, {3, 1}, {6, 2}, {5, 1}}, NULL},
        {4, 2, {{4, 3}, {1, 4}}, NULL},
        {4, -1, {{0}}, "bad number of lines"},
        {9, 26, {{1, 8}, {5, 3}, {2, 4}, {3, 6}, {3, 8}, {7, 5}, {6, 1}, {4, 7}, {1, 2}, {1, 5}, {6, 4}, {5, 8}, {7, 1}, {3, 7}, {3, 2}, {8, 9}, {2, 7}, {8, 7}, {4, 9}, {1, 9}, {4, 8}, {2, 5}, {5, 9}}, "bad number of lines"},
        {8, 14, {{8, 3}, {8, 5}, {6, 5}, {5, 4}, {4, 1}, {6, 2}, {8, 6}, {7, 2}, {3, 4}, {3, 2}, {1, 5}, {2, 4}, {8, 7}, {2, 5}}, "impossible to sort"},
        {2, 1, {{1, 2}}, NULL},
        {5, 1, {{5, 3}}, NULL},
        {9, 14, {{4, 7}, {9, 6}, {6, 3}, {4, 2}, {1, 8}, {6, 8}, {5, 2}, {1, 6}, {5, 7}, {7, 2}, {2, 1}, {3, 5}, {4, 1}, {9, 8}}, "impossible to sort"},
        {3, 2, {{1, 3}, {2, 1}}, NULL},
        {4, 4, {{2, 4}, {1, 3}, {4, 3}, {1, 4}}, NULL},
        {5, 7, {{4, 2}, {2, 3}, {2, 1}, {4, 5}, {5, 3}, {5, 2}, {4, 1}}, NULL},
        {2, 4, {{1, 1}, {1, 2}, {2, 1}, {2, 2}}, "bad number of edges"},
        {2, 2, {{1, 1}, {1, 2}}, "bad number of edges"},
        {N_MAX+1, 1, {{1, 1}}, "bad number of vertices"},
        {8, 16, {{6, 7}, {6, 4}, {8, 1}, {8, 3}, {2, 7}, {6, 3}, {2, 6}, {1, 7}, {2, 3}, {3, 7}, {4, 3}, {6, 5}, {7, 5}, {3, 1}, {1, 5}, {4, 2}}, "impossible to sort"},
        {6, 14, {{5, 1}, {5, 2}, {1, 6}, {5, 6}, {2, 6}, {1, 2}, {4, 3}, {6, 4}, {5, 3}, {5, 4}, {4, 1}, {3, 2}, {3, 1}, {6, 3}}, "impossible to sort"},
        {2, 1, {{1, 2}}, NULL},
        {4, 5, {{4, 1}, {2, 4}, {3, 1}, {3, 2}, {2, 1}}, NULL},
        {3, 1, {{1, 2}}, NULL},
        {3, 2, {{1, 2}, {4, 2}}, "bad vertex"},
        {5, 9, {{4, 3}, {4, 2}, {2, 1}, {1, 4}, {1, 3}, {2, 5}, {5, 3}, {3, 2}, {1, 5}}, "impossible to sort"},
        {7, 10, {{6, 1}, {7, 1}, {5, 4}, {7, 6}, {7, 3}, {2, 7}, {7, 4}, {2, 1}, {2, 3}, {1, 4}}, NULL},
        {2, 1, {{1, 2}}, NULL},
        {5, 10, {{2, 4}, {1, 4}, {1, 3}, {5, 2}, {5, 4}, {3, 5}, {2, 1}, {1, 5}, {2, 3}, {3, 4}}, "impossible to sort"},
        {2, 1, {{1, 2}}, NULL},
        {3, 2, {{1, 2}, {2, 4}}, "bad vertex"},
        {3, 2, {{1, 2}, {2, -1}}, "bad vertex"},
        {10, 28, {{3, 7}, {8, 7}, {9, 3}, {1, 4}, {2, 10}, {2, 6}, {10, 4}, {7, 5}, {5, 4}, {2, 9}, {8, 6}, {7, 6}, {1, 9}, {4, 9}, {10, 9}, {2, 3}, {9, 7}, {7, 2}, {2, 5}, {5, 8}, {6, 9}, {5, 3}, {6, 4}, {4, 8}, {2, 1}, {10, 7}, {5, 10}, {6, 10}}, "impossible to sort"},
        {10, 27, {{3, 10}, {2, 9}, {1, 5}, {7, 8}, {4, 3}, {2, 6}, {6, 3}, {2, 1}, {8, 4}, {5, 7}, {5, 4}, {8, 5}, {2, 10}, {8, 2}, {6, 9}, {3, 1}, {5, 9}, {6, 10}, {5, 3}, {1, 6}, {5, 2}, {9, 4}, {9, 8}, {2, 7}, {2, 3}, {9, 7}, {7, 1}}, "impossible to sort"},
        {10, 26, {{8, 6}, {4, 2}, {8, 10}, {5, 8}, {6, 3}, {10, 6}, {3, 4}, {9, 3}, {4, 7}, {3, 1}, {9, 8}, {10, 2}, {5, 1}, {6, 5}, {8, 4}, {9, 7}, {10, 3}, {5, 9}, {2, 1}, {9, 2}, {4, 6}, {5, 7}, {7, 3}, {6, 7}, {9, 6}, {10, 9}}, "impossible to sort"},
        {5, 6, {{4, 3}, {1, 4}, {5, 1}, {3, 5}, {1, 2}, {5, 2}}, "impossible to sort"},
        {8, 8, {{6, 3}, {4, 2}, {7, 4}, {1, 6}, {4, 1}, {2, 1}, {7, 6}, {7, 3}}, NULL},
        {3, 2, {{1, 2}, {-1, 2}}, "bad vertex"},
        {5, 6, {{1, 4}, {4, 5}, {2, 3}, {1, 3}, {5, 3}, {5, 2}}, NULL},
        {3, 2, {{3, 2}, {1, 3}}, NULL},
        // Edges across byte boundaries, including rows not aligned to a byte.
        {7, 6, {{7, 1}, {1, 6}, {6, 2}, {2, 5}, {5, 3}, {3, 4}}, NULL},
        {8, 7, {{7, 8}, {8, 1}, {1, 6}, {6, 2}, {2, 5}, {5, 3}, {3, 4}}, NULL},
        {9, 8, {{7, 8}, {8, 9}, {9, 1}, {1, 6}, {6, 2}, {2, 5}, {5, 3}, {3, 4}}, NULL},
        {15, 4, {{15, 1}, {1, 8}, {8, 9}, {9, 15}}, "impossible to sort"},
        {16, 5, {{1, 8}, {1, 9}, {1, 16}, {16, 15}, {15, 8}}, NULL},
        {17, 5, {{17, 1}, {1, 8}, {8, 9}, {9, 16}, {16, 17}}, "impossible to sort"},
        {N_MAX, M_MAX, {{0}}, NULL, Ascending},
        {N_MAX, M_MAX, {{0}}, NULL, Descending},
        {N_MAX, M_MAX, {{0}}, NULL, Permuted},
        {N_MAX, M_MAX, {{0}}, "impossible to sort", Cyclic},
};

static int Rank(int vertex)
{
    switch (testInOut[testN].graph) {
    case Descending:
        return N_MAX - 1 - vertex;
    case Permuted:
    case Cyclic:
        // An odd multiplier permutes all residues modulo 4096.
        return (1093 * vertex + 737) % N_MAX;
    default:
        return vertex;
    }
}

static void FeedDense(FILE *in)
{
    int i, j;
    for (i = 0; i < N_MAX; i++) {
        const int a = Rank(i);
        for (j = i + 1; j < N_MAX; j++) {
            const int b = Rank(j);
            // Reversing the edge between first and last creates a cycle at M_MAX.
            const int reverse = testInOut[testN].graph == Cyclic &&
                                ((a == 0 && b == N_MAX - 1) || (b == 0 && a == N_MAX - 1));
            if (reverse ? a > b : a < b) {
                fprintf(in, "%d %d\n", i + 1, j + 1);
            } else {
                fprintf(in, "%d %d\n", j + 1, i + 1);
            }
        }
    }
}

static int Feed(void)
{
    FILE *const in = fopen("in.txt", "w");
    if (!in) {
        printf("can't create in.txt. No space on disk?\n");
        return -1;
    }
    fprintf(in, "%d\n", testInOut[testN].N);
    if (testInOut[testN].M >= 0) {
        fprintf(in, "%d\n", testInOut[testN].M);
    }
    if (testInOut[testN].graph == Explicit) {
        int i;
        for (i = 0; i < testInOut[testN].M && testInOut[testN].G[i].a != 0; i++) {
            fprintf(in, "%d %d\n", testInOut[testN].G[i].a, testInOut[testN].G[i].b);
        }
    } else {
        FeedDense(in);
    }
    if (ferror(in)) {
        fclose(in);
        return -1;
    }
    return fclose(in);
}

static const char *CheckOrder(FILE *out)
{
    int position[N_MAX] = {0};
    int i;
    for (i = 0; i < testInOut[testN].N; i++) {
        int vertex;
        if (ScanInt(out, &vertex) == Fail) {
            return Fail;
        }
        if (vertex < 1 || vertex > testInOut[testN].N || position[vertex - 1] != 0) {
            printf("wrong output -- ");
            return Fail;
        }
        position[vertex - 1] = i + 1;
        if (testInOut[testN].graph != Explicit && Rank(vertex - 1) != i) {
            printf("wrong output -- ");
            return Fail;
        }
    }
    if (testInOut[testN].graph == Explicit) {
        for (i = 0; i < testInOut[testN].M; i++) {
            if (position[testInOut[testN].G[i].a - 1] >= position[testInOut[testN].G[i].b - 1]) {
                printf("wrong output -- ");
                return Fail;
            }
        }
    }
    return Pass;
}

static int Check(void)
{
    FILE *const out = fopen("out.txt", "r");
    const char *fact;
    const char *msg = testInOut[testN].msg;
    if (!out) {
        printf("can't open out.txt\n");
        return -1;
    }
    if (msg) {
        char bufMsg[128] = {0};
        fact = ScanChars(out, sizeof(bufMsg), bufMsg);
        const size_t len = strlen(msg);
        if (fact == Pass && (_strnicmp(msg, bufMsg, len) != 0 ||
                             bufMsg[len + strspn(bufMsg + len, " \t\r")] != '\0')) {
            printf("wrong output -- ");
            fact = Fail;
        }
    } else {
        fact = CheckOrder(out);
    }
    if (fact == Pass && HaveGarbageAtTheEnd(out)) {
        fact = Fail;
    }
    fclose(out);
    printf("%s\n", fact);
    return fact == Fail;
}

TLabTest GetLabTest(int testIdx) {
    TLabTest test = {Feed, Check};
    testN = testIdx;
    return test;
}

int GetTestCount(void) {
    return sizeof(testInOut)/sizeof(testInOut[0]);
}

const char* GetTesterName(void) {
    return "Lab 7 Topological Sort";
}

int GetTestTimeout(void) {
    return 6000;
}

size_t GetTestMemoryLimit(void) {
    const size_t n = (size_t)testInOut[testN].N;
    return (n * n + 7) / 8 + 9 * n + 4 * 1024 * 1024;
}
