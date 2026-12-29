#include "testLab.h"
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

static int testN = 0;
static const struct {const char *const in, *const out[16]; int n;} testInOut[] = {
    {"4\n0 0\n3 2\n6 2\n5 0\n0\n3 1", {"IN"}, 1},
    {"4\n0 0\n0 6\n6 6\n6 0\n1\n4\n3 3\n3 5\n5 5\n5 3\n2 2\n4 4", {"IN", "OUT"}, 2},
    {"2\n0 0\n6 6\n1\n4\n3 3\n3 5\n5 5\n5 3\n2 2\n4 4", {"bad input"}, 1},
    {"4\n0 0\n10 0\n10 10\n0 10\n1\n8\n8 5\n8 8\n5 8\n5 7\n7 7\n7 6\n6 6\n6 5\n5 5\n6 6\n7 7\n9 9\n1 1\n11 11\n6 5", {"IN","OUT","OUT","IN","IN","OUT","OUT"}, 7},
    {"", {"bad input"}, 1},
    {"6\n1 2\n3 9\n7 11\n11 9\n9 5\n5 4\n1\n3\n4 5\n7 10\n8 6\n3 1\n2 3\n3 4\n6 6", {"OUT", "IN", "IN", "OUT"}, 4},
    {"3\n2 2\n8 13\n12 2\n1\n8\n6 4\n7 4", {"bad input"}, 1},
    {"4\n0 0\n0 5\n5 5\n5 0\n0\n0 0\n",{"IN"}, 1},
    {"3\n0 0\n2 2\n4 4\n0\n1 1\n",{"IN"}, 1},
    {"4\n0 0\n1 0\n1 1\n0 1\n-5\n",{"bad input"}, 1},
    {"3\n0 0\n1 x\n2 2\n0\n",{"bad input"}, 1},
    {"5\n", {"bad input"}, 1},
    {"5\n0 0\n0 6\n6 6\n6 0\n3 3\n1\n3\n2 2\n4 2\n3 3\n3 3\n3 4\n7 7\n",{"OUT","IN","OUT"}, 3},
    {"0\n1\n3\n0 0\n1 1\n2 2\n1 1\n",{"bad input"}, 1},
    {"6\n0 0\n5 0\n5 5\n3 5\n3 2\n0 2\n0\n2 1\n4 4\n-1 0\n5 2\n",{"IN","IN","OUT","IN"}, 4},
    {"4\n0 0\n0 4\n4 4\n4 0\n1\n4\n0 0\n0 4\n4 4\n4 0\n2 2\n5 5\n",{"OUT","OUT"}, 2},
    {"4\n0 0\n1 0\n1 1\n0 1\n1\n2\n0 0\n1 1\n",{"bad input"}, 1},
    {"4\n-5 -5\n-5 0\n0 0\n0 -5\n1\n3\n-4 -4\n-4 -1\n-1 -1\n-3 -3\n-6 -6\n-2 -2\n",{"OUT","OUT","OUT"}, 3},
    {"6\n0 0\n4 0\n4 2\n2 2\n2 4\n0 4\n0\n1 1\n3 1\n3 3\n1 3\n",{"IN","IN","OUT","IN"}, 4},
    {"3\n2 2\n8 13\n12 2\n1\n8\n6 4\n7 4\n8 5\n8 6\n7 7\n6 7\n5 6\n5 5\n3 2\n6 5\n7 2\n8 8\n13 8\n12 2", {"IN","OUT","IN","IN","OUT","IN"}, 6},
    {"5\n1 1\n4 10\n12 4\n7 6\n5 5\n2\n3\n2 3\n5 6\n4 8\n3\n6 6\n7 7\n5 8\n2 1\n3 5\n4 6\n4 5\n6 7\n10 7\n3 10", {"OUT", "OUT", "OUT", "OUT", "OUT", "OUT", "OUT"},7},
    {"6\n3 3\n1 5\n5 11\n8 7\n8 2\n5 1\n2\n3\n3 7\n6 7\n5 9\n4\n4 3\n6 3\n6 6\n3 6\n6 2\n7 3\n7 6\n8 4\n2 5",{"IN", "IN", "IN", "IN", "IN"}, 5},
    {"7\n6 3\n1 5\n2 9\n1 11\n7 11\n5 8\n4 6\n2\n4\n4 7\n3 8\n3 10\n5 10\n4\n4 4\n2 5\n3 7\n4 5\n3 5\n3 6\n2 8\n2 10\n3 11\n4 9\n3 9\n4 10\n5 1", {"OUT", "OUT","IN","IN","IN","OUT","OUT","OUT","OUT"},9},
};

static unsigned int g_randomSeed = 0;

static void InitializeRandomSeed(void) {
    unsigned int seed_val = 0;
    const char* seed_str_env = getenv("RANDOM_SEED");

    if (seed_str_env != NULL) {
        seed_val = (unsigned int)strtoul(seed_str_env, NULL, 10);
    } else {
        seed_val = (unsigned int)time(NULL);
    }

    g_randomSeed = seed_val;
    srand(g_randomSeed);
}

static int FeedFromArray(void) {
    FILE *const in = fopen("in.txt", "w+");
    if (in == NULL) {
        printf("can't create in.txt. No space on disk?\n");
        return -1;
    }
    fprintf(in, "%s", testInOut[testN].in);
    fclose(in);
    return 0;
}

static int CheckFromArray(void) {
    FILE* const out = fopen("out.txt", "r");
    if (out == NULL) {
        printf("can't open out.txt\n");
        testN++;
        return -1;
    }
    const char* status = Pass;
    for (int i = 0; i < testInOut[testN].n; ++i) {
        char perm[32];
        status = ScanChars(out, sizeof(perm), perm);
        if (status != Pass || strcmp(testInOut[testN].out[i], perm) != 0) {
            status = Fail;
            printf("wrong output -- ");
            break;
        }
    }
    if (status == Pass && HaveGarbageAtTheEnd(out)) {
        status = Fail;
    }
    fclose(out);
    printf("%s\n", status);
    ++testN;
    return status == Fail;
}

enum { Cell = 5, QueryCount = 4000 };
static const char* expected[QueryCount];

// The eight vertices cut just the four corners off a 4 by 4 integer grid.
// The edge of a hole is excluded from the result.
static int InHole(int x, int y, const unsigned char* used, int width, int height) {
    if (x < 1 || y < 1) {
        return 0;
    }
    int column = (x - 1) / Cell, row = (y - 1) / Cell;
    if (column >= width || row >= height || !used[row * width + column]) {
        return 0;
    }
    int dx = (x - 1) % Cell, dy = (y - 1) % Cell;
    return dx <= 3 && dy <= 3 && (dx == 1 || dx == 2 || dy == 1 || dy == 2);
}

static void WriteSquare(FILE* in) {
    fprintf(in, "16000\n");
    for (int y = 0; y < 4000; ++y) fprintf(in, "0 %d\n", y);
    for (int x = 0; x < 4000; ++x) fprintf(in, "%d 4000\n", x);
    for (int y = 4000; y > 0; --y) fprintf(in, "4000 %d\n", y);
    for (int x = 4000; x > 0; --x) fprintf(in, "%d 0\n", x);
}

static void WriteTriangle(FILE* in) {
    fprintf(in, "16000\n");
    for (int y = 1; y <= 6000; ++y) fprintf(in, "0 %d\n", y);
    for (int i = 1; i <= 2000; ++i) fprintf(in, "%d %d\n", 4 * i, 6000 - 3 * i);
    for (int x = 7999; x >= 0; --x) fprintf(in, "%d 0\n", x);
}

static int FeedLarge(int triangle) {
    const int width = ((triangle ? 8000 : 4000) - 4) / Cell;
    const int height = ((triangle ? 6000 : 4000) - 4) / Cell;
    const int dx[8] = {1, 2, 3, 3, 2, 1, 0, 0};
    const int dy[8] = {0, 0, 1, 2, 3, 3, 2, 1};
    unsigned char* used = calloc((size_t)width * height, 1);
    if (!used) {
        return -1;
    }
    FILE* in = fopen("in.txt", "w");
    if (!in) {
        free(used);
        printf("can't create in.txt\n");
        return -1;
    }
    InitializeRandomSeed();
    printf("Creating large test, RANDOM_SEED=%u... ", g_randomSeed);
    if (triangle) {
        WriteTriangle(in);
    } else {
        WriteSquare(in);
    }

    fprintf(in, "1000\n");
    for (int placed = 0; placed < 1000;) {
        int col = rand() % width;
        int row = rand() % height;
        int index = row * width + col;
        if (used[index]) continue;
        used[index] = 1;
        fprintf(in, "8\n");
        for (int k = 0; k < 8; ++k) {
            fprintf(in, "%d %d\n", 1 + col * Cell + dx[k], 1 + row * Cell + dy[k]);
        }
        ++placed;
    }

    for (int i = 0; i < QueryCount; ++i) {
        int x = triangle ? rand() % 10001 - 2000 : rand() % 6001 - 1000;
        int y = triangle ? rand() % 10001 - 2000 : rand() % 6001 - 1000;
        int inside = x >= 0 && y >= 0 &&
                     (triangle ? 3 * x + 4 * y <= 24000 : x <= 4000 && y <= 4000);
        expected[i] = inside && !InHole(x, y, used, width, height) ? "IN" : "OUT";
        fprintf(in, "%d %d\n", x, y);
    }
    free(used);
    int failed = ferror(in);
    return fclose(in) || failed ? -1 : 0;
}

static int FeederBigSquare(void) { return FeedLarge(0); }
static int FeederBigTriangle(void) { return FeedLarge(1); }

static int CheckLarge(void) {
    FILE* out = fopen("out.txt", "r");
    if (!out) {
        printf("can't open out.txt\n");
        return -1;
    }
    int ok = 1;
    for (int i = 0; i < QueryCount; ++i) {
        char line[32];
        if (ScanChars(out, sizeof(line), line) != Pass || strcmp(line, expected[i]) != 0) {
            printf("wrong answer for point %d -- ", i + 1);
            ok = 0;
            break;
        }
    }
    ok = ok && !HaveGarbageAtTheEnd(out);
    fclose(out);
    printf("%s\n", ok ? Pass : Fail);
    ++testN;
    return !ok;
}

const TLabTest LabTests[] = {
    {FeedFromArray, CheckFromArray}, //1
    {FeedFromArray, CheckFromArray}, //2
    {FeedFromArray, CheckFromArray}, //3
    {FeedFromArray, CheckFromArray}, //4
    {FeedFromArray, CheckFromArray}, //5
    {FeedFromArray, CheckFromArray}, //6
    {FeedFromArray, CheckFromArray}, //7
    {FeedFromArray, CheckFromArray}, //8
    {FeedFromArray, CheckFromArray}, //9
    {FeedFromArray, CheckFromArray}, //10
    {FeedFromArray, CheckFromArray}, //11
    {FeedFromArray, CheckFromArray}, //12
    {FeedFromArray, CheckFromArray}, //13
    {FeedFromArray, CheckFromArray}, //14
    {FeedFromArray, CheckFromArray}, //15
    {FeedFromArray, CheckFromArray}, //16
    {FeedFromArray, CheckFromArray}, //17
    {FeedFromArray, CheckFromArray}, //18
    {FeedFromArray, CheckFromArray}, //19
    {FeedFromArray, CheckFromArray}, //20
    {FeedFromArray, CheckFromArray}, //21
    {FeedFromArray, CheckFromArray}, //22
    {FeedFromArray, CheckFromArray}, //23
    {FeederBigSquare, CheckLarge}, //24
    {FeederBigTriangle, CheckLarge} //25
};

TLabTest GetLabTest(int testIdx) {
    return LabTests[testIdx];
}

int GetTestCount(void) {
    return sizeof(LabTests)/sizeof(LabTests[0]);
}

const char* GetTesterName(void) {
    return "Lab Ray Casting";
}

int GetTestTimeout(void) {
    return 3000;
}

size_t GetTestMemoryLimit(void) {
    return MIN_PROCESS_RSS_BYTES + 3*1024*1024;
}
