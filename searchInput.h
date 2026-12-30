#pragma once

#include <stdio.h>
#include <string.h>

// The match after the zero byte must still appear in the trace.
static const char NulInText[] = "abc\nabc\0abc";

typedef struct {
    const char *in;
    int n, out[64];
    size_t inputSize;  // Optional for inputs without embedded zero bytes.
} TSearchCase;

static int WriteSearchInput(const TSearchCase *item) {
    FILE *in = fopen("in.txt", "wb");
    if (in == NULL) {
        printf("can't create in.txt. No space on disk?\n");
        return -1;
    }
    const size_t size = item->inputSize ? item->inputSize : strlen(item->in);
    const size_t written = fwrite(item->in, 1, size, in);
    if (fclose(in) != 0 || written != size) {
        printf("can't write in.txt. No space on disk?\n");
        return -1;
    }
    return 0;
}
