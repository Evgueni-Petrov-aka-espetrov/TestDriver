#include "testLab.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum testConst
{
    N_MAX = 2000,
};

static int testN = 0;

static const struct testInOut
{
    int N, M;
    struct edge
    {
        int from, to;
    } G[50];
    const char *msg;
    int cnt;
    // Label of each vertex, in numerical order: the least vertex in its SCC.
    int component[18];

} testInOut[] = {
    /*1*/ {3, 2, {{1, 2}, {2, 3}}, NULL, 3, {1, 2, 3}},
    /*2*/ {3, 3, {{1, 2}, {2, 3}, {3, 1}}, NULL, 1, {1, 1, 1}},
    /*3*/ {3, 4, {{1, 2}, {2, 3}, {3, 1}, {1, 2}}, "Bad number of edges", 0, {0}},
    /*4*/ {3, 2, {{2, 1}, {3, 2}}, NULL, 3, {1, 2, 3}},
    /*5*/ {4, -1, {{0}}, "Bad number of lines", 0, {0}},
    /*6*/ {3, 2, {{1, 2}, {-1, 2}}, "Bad vertex", 0, {0}},
    /*7*/ {3, 2, {{1, 2}, {2, 4}}, "Bad vertex", 0, {0}},
    /*8*/ {3, 2, {{1, 2}, {2, -1}}, "Bad vertex", 0, {0}},
    /*9*/ {3, 2, {{1, 2}, {4, 2}}, "Bad vertex", 0, {0}},
    /*10*/ {2, 4, {{1, 1}, {1, 2}, {2, 1}, {2, 2}}, "Bad number of edges", 0, {0}},
    /*11*/ {2, 2, {{1, 1}, {1, 2}}, "Bad number of edges", 0, {0}},
    /*12*/ {N_MAX + 1, 1, {{1, 1}}, "Bad number of vertices", 0, {0}},
    /*13*/ {9, 26, {{1, 8}, {5, 3}, {2, 4}, {3, 6}, {3, 8}, {7, 5}, {6, 1}, {4, 7}, {1, 2}, {1, 5}, {6, 4}, {5, 8}, {7, 1}, {3, 7}, {3, 2}, {8, 9}, {2, 7}, {8, 7}, {4, 9}, {1, 9}, {4, 8}, {2, 5}, {5, 9}}, "Bad number of lines", 0, {0}},
    /*14*/ {4, 6, {{1, 2}, {1, 3}, {2, 3}, {3, 4}, {4, 2}, {4, 3}}, NULL, 2, {1, 2, 2, 2}},
    /*15*/ {5, 7, {{1, 2}, {2, 3}, {3, 4}, {4, 5}, {5, 3}, {3, 1}, {5, 2}}, NULL, 1, {1, 1, 1, 1, 1}},
    /*16*/ {5, 6, {{1, 2}, {1, 5}, {2, 3}, {3, 4}, {4, 2}, {5, 4}}, NULL, 3, {1, 2, 2, 2, 5}},
    /*17*/ {6, 9, {{1, 2}, {2, 3}, {3, 1}, {1, 4}, {4, 5}, {5, 6}, {6, 4}, {2, 5}, {6, 3}}, NULL, 1, {1, 1, 1, 1, 1, 1}},
    /*18*/ {7, 11, {{1, 2}, {2, 3}, {3, 4}, {4, 5}, {5, 6}, {6, 7}, {7, 6}, {1, 3}, {2, 4}, {5, 7}, {3, 6}}, NULL, 6, {1, 2, 3, 4, 5, 6, 6}},
    /*19*/ {8, 13, {{1, 2}, {2, 3}, {3, 4}, {4, 5}, {5, 6}, {6, 7}, {7, 8}, {8, 6}, {1, 5}, {2, 6}, {3, 7}, {4, 8}, {5, 3}}, NULL, 4, {1, 2, 3, 3, 3, 6, 6, 6}},
    /*20*/ {9, 14, {{1, 2}, {2, 3}, {3, 4}, {4, 5}, {5, 6}, {6, 7}, {7, 8}, {8, 9}, {9, 7}, {1, 3}, {2, 4}, {3, 5}, {4, 6}, {5, 7}}, NULL, 7, {1, 2, 3, 4, 5, 6, 7, 7, 7}},
    /*21*/ {12, 13, {{2, 1}, {2, 4}, {2, 6}, {3, 6}, {4, 7}, {5, 2}, {5, 8}, {6, 2}, {7, 11}, {8, 11}, {10, 7}, {11, 9}, {12, 9}}, NULL, 11, {1, 2, 3, 4, 5, 2, 7, 8, 9, 10, 11, 12}},
    /*22*/ {12, 20, {{1, 4}, {2, 4}, {2, 5}, {2, 6}, {2, 3}, {3, 6}, {4, 1}, {4, 5}, {4, 8}, {5, 4}, {7, 4}, {7, 11}, {8, 7}, {8, 5}, {8, 6}, {8, 11}, {8, 12}, {10, 7}, {11, 7}, {11, 12}}, NULL, 7, {1, 2, 3, 1, 1, 6, 1, 1, 9, 10, 1, 12}},
    /*23*/ {13, 18, {{1, 2}, {2, 3}, {3, 4}, {4, 5}, {5, 6}, {6, 7}, {7, 8}, {8, 9}, {9, 10}, {10, 11}, {11, 12}, {12, 13}, {13, 11}, {1, 7}, {2, 8}, {3, 9}, {4, 10}, {5, 11}}, NULL, 11, {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 11, 11}},
    /*24*/ {18, 27, {{1, 8}, {2, 9}, {3, 6}, {4, 3}, {6, 9}, {6, 10}, {7, 6}, {7, 4}, {8, 5}, {8, 15}, {9, 2}, {9, 6}, {9, 13}, {10, 9}, {10, 13}, {12, 8}, {12, 13}, {13, 12}, {13, 9}, {13, 10}, {14, 18}, {15, 16}, {16, 15}, {16, 17}, {17, 16}, {17, 15}, {18, 15}}, NULL, 11, {1, 2, 3, 4, 5, 2, 7, 8, 2, 2, 11, 2, 2, 14, 15, 15, 15, 18}},
    /*25*/ {18, 28, {{1, 5}, {1, 8}, {1, 15}, {2, 3}, {4, 3}, {4, 7}, {5, 8}, {6, 3}, {6, 5}, {7, 3}, {8, 9}, {9, 6}, {9, 10}, {9, 12}, {10, 7}, {10, 9}, {10, 11}, {11, 4}, {11, 18}, {12, 8}, {13, 12}, {13, 17}, {14, 10}, {16, 13}, {16, 15}, {17, 13}, {17, 14}, {17, 18}}, NULL, 12, {1, 2, 3, 4, 5, 5, 7, 5, 5, 5, 11, 5, 13, 14, 15, 16, 13, 18}},
    /*26*/ {18, 32, {{1, 5}, {1, 15}, {2, 5}, {2, 6}, {3, 4}, {4, 7}, {5, 1}, {5, 2}, {5, 8}, {6, 5}, {6, 7}, {8, 5}, {8, 12}, {8, 15}, {9, 10}, {9, 12}, {10, 7}, {11, 7}, {11, 14}, {12, 8}, {13, 9}, {13, 12}, {13, 14}, {13, 16}, {14, 10}, {14, 13}, {15, 8}, {15, 16}, {16, 12}, {17, 16}, {17, 18}, {18, 11}}, NULL, 10, {1, 1, 3, 4, 1, 1, 7, 1, 9, 10, 11, 1, 13, 13, 1, 1, 17, 18}},
    /*27*/ {18, 34, {{1, 2}, {2, 5}, {2, 6}, {3, 2}, {3, 4}, {4, 18}, {5, 6}, {6, 7}, {6, 9}, {7, 4}, {7, 6}, {7, 9}, {8, 9}, {8, 12}, {8, 15}, {9, 5}, {9, 12}, {10, 7}, {10, 11}, {10, 13}, {11, 4}, {11, 10}, {11, 18}, {13, 12}, {13, 14}, {14, 13}, {14, 18}, {15, 8}, {15, 16}, {16, 12}, {16, 18}, {17, 13}, {17, 18}, {18, 11}}, NULL, 8, {1, 2, 3, 4, 4, 4, 4, 8, 4, 4, 4, 12, 4, 4, 8, 16, 17, 4}},
    /*28*/ {18, 23, {{1, 8}, {2, 3}, {2, 5}, {2, 6}, {3, 6}, {4, 3}, {5, 1}, {6, 5}, {6, 7}, {7, 4}, {7, 6}, {7, 11}, {8, 1}, {8, 12}, {11, 10}, {13, 12}, {13, 16}, {13, 17}, {14, 17}, {14, 18}, {15, 8}, {16, 17}, {17, 16}}, NULL, 13, {1, 2, 3, 3, 5, 3, 3, 1, 9, 10, 11, 12, 13, 14, 15, 16, 16, 18}}};

static size_t LabMemoryLimit = MIN_PROCESS_RSS_BYTES;

static int FeedFromArray(void)
{
    FILE *const in = fopen("in.txt", "w+");
    int i;
    if (!in)
    {
        printf("can't create in.txt. No space on disk?\n");
        return -1;
    }
    if (testInOut[testN].N >= 0)
    {
        fprintf(in, "%d\n", testInOut[testN].N);
    }
    if (testInOut[testN].M >= 0)
    {
        fprintf(in, "%d\n", testInOut[testN].M);
    }
    for (i = 0; i < testInOut[testN].M && testInOut[testN].G[i].from != 0; i++)
    {
        fprintf(in, "%d %d\n", testInOut[testN].G[i].from, testInOut[testN].G[i].to);
    }
    fclose(in);
    LabMemoryLimit = testInOut[testN].N * 10 + (testInOut[testN].M > 0 ? testInOut[testN].M * 2 : 0) + MIN_PROCESS_RSS_BYTES;
    return 0;
}

// A NULL label array denotes a DAG: each vertex is a separate component.
static int CheckComponents(FILE* out, int n, int count, const int* labels)
{
    char line[6 * N_MAX + 1];
    unsigned char seen[N_MAX] = {0};
    int total = 0;
    char expected[16];
    snprintf(expected, sizeof(expected), "%d", count);
    if (ScanChars(out, sizeof(line), line) != Pass || strcmp(line, expected) != 0)
        return 0;

    for (int i = 0; i < count; ++i) {
        if (ScanChars(out, sizeof(line), line) != Pass)
            return 0;

        int first = 0, prev = 0;
        for (char* s = strtok(line, " \t"); s; s = strtok(NULL, " \t")) {
            char* end;
            long v = strtol(s, &end, 10);
            if (*end || v <= prev || v > n || seen[v - 1])
                return 0;

            if (!first)
                first = (int)v;
            if ((labels ? labels[v - 1] : v) != first)
                return 0;

            seen[v - 1] = 1;
            prev = (int)v;
            ++total;
        }
        if (!first)
            return 0;
    }
    return total == n;
}

static int Check(void)
{
    FILE* out = fopen("out.txt", "r");
    const int index = testN++;
    if (!out) {
        printf("can't open out.txt\n");
        return -1;
    }

    int ok;
    if (index >= (int)(sizeof(testInOut) / sizeof(testInOut[0]))) {
        ok = CheckComponents(out, N_MAX, N_MAX, NULL);
    } else {
        const struct testInOut* test = &testInOut[index];
        if (test->msg) {
            char line[128];
            ok = ScanChars(out, sizeof(line), line) == Pass && SameAnswer(test->msg, line);
        } else {
            ok = CheckComponents(out, test->N, test->cnt, test->component);
        }
    }

    ok = ok && !HaveGarbageAtTheEnd(out);
    fclose(out);
    printf("%s\n", ok ? Pass : Fail);
    return !ok;
}

static int feederBig(void)
{
    FILE *const in = fopen("in.txt", "w+");

    if (!in)
    {
        printf("can't create in.txt. No space on disk?\n");
        return -1;
    }

    fprintf(in, "%d\n", N_MAX);
    fprintf(in, "%d\n", N_MAX * (N_MAX - 1) / 2);

    for (int i = 0; i + 1 < N_MAX; i++)
    {
        for (int j = i + 1; j < N_MAX; j++)
            fprintf(in, "%d %d\n", i + 1, j + 1);
    }

    fclose(in);

    LabMemoryLimit = N_MAX * 10 + N_MAX * (N_MAX - 1) + MIN_PROCESS_RSS_BYTES;

    return 0;
}

static int feederBig1(void)
{
    FILE *const in = fopen("in.txt", "w+");

    if (!in)
    {
        printf("can't create in.txt. No space on disk?\n");
        return -1;
    }

    fprintf(in, "%d\n", N_MAX);
    fprintf(in, "%d\n", N_MAX * (N_MAX - 1) / 2);

    for (int i = 0; i + 1 < N_MAX; i++)
    {
        for (int j = i + 1; j < N_MAX; j++)
            fprintf(in, "%d %d\n", j + 1, i + 1);
    }

    fclose(in);

    LabMemoryLimit = N_MAX * 10 + N_MAX * (N_MAX - 1) + MIN_PROCESS_RSS_BYTES;

    return 0;
}

const TLabTest LabTests[] = {
    {FeedFromArray, Check},  // 1
    {FeedFromArray, Check},  // 2
    {FeedFromArray, Check},  // 3
    {FeedFromArray, Check},  // 4
    {FeedFromArray, Check},  // 5
    {FeedFromArray, Check},  // 6
    {FeedFromArray, Check},  // 7
    {FeedFromArray, Check},  // 8
    {FeedFromArray, Check},  // 9
    {FeedFromArray, Check},  // 10
    {FeedFromArray, Check},  // 11
    {FeedFromArray, Check},  // 12
    {FeedFromArray, Check},  // 13
    {FeedFromArray, Check},  // 14
    {FeedFromArray, Check},  // 15
    {FeedFromArray, Check},  // 16
    {FeedFromArray, Check},  // 17
    {FeedFromArray, Check},  // 18
    {FeedFromArray, Check},  // 19
    {FeedFromArray, Check},  // 20
    {FeedFromArray, Check},  // 21
    {FeedFromArray, Check},  // 22
    {FeedFromArray, Check},  // 23
    {FeedFromArray, Check},  // 24
    {FeedFromArray, Check},  // 25
    {FeedFromArray, Check},  // 26
    {FeedFromArray, Check},  // 27
    {FeedFromArray, Check},  // 28
    {feederBig, Check},      // 29
    {feederBig1, Check}        // 30
};

TLabTest GetLabTest(int testIdx)
{
    return LabTests[testIdx];
}

int GetTestCount(void)
{
    return sizeof(LabTests) / sizeof(LabTests[0]);
}

const char *GetTesterName(void)
{
    return "Lab Kosorajo";
}

int GetTestTimeout(void)
{
    return 2000;
}

size_t GetTestMemoryLimit(void)
{
    return LabMemoryLimit;
}
