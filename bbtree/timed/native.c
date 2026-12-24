/* Timing-only driver for the checked native returning invocation.
 * All file acquisition and output validation occur outside the timed stage.
 * Select the exact authored entry and its verified native argument shape
 * when linking its generated LLVM module. No map implementation lives here. */
#include <errno.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "scalar.h"

#ifndef ENTRY
#error "Define ENTRY to the generated native callable"
#endif
#ifndef MODE
#error "Define MODE: 1 = two borrowed Series; 2 = Series plus scalar"
#endif

extern uint64_t actual_clock(uint8_t unit);
static unsigned samples;
static uint64_t live[2], expected_first, expected_second;
static void *bindings, *probes;

static void fail(const char *message) {
    fprintf(stderr, "%s\n", message);
    exit(4);
}

uint64_t lang_monotonic_clock_now(uint8_t unit) {
    if (samples >= 2) fail("Unexpected extra clock observation");
    live[samples++] = lang_heap_live();
    return actual_clock(unit);
}

static void complete(void *context, uint64_t elapsed, uint64_t first,
                     uint64_t second) {
    if (context || samples != 2 || lang_heap_live() != 0 ||
        first != expected_first || second != expected_second) {
        fprintf(stderr, "Invalid result %" PRIu64 " %" PRIu64 "\n", first, second);
        exit(4);
    }
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 "\n",
           first, second, elapsed, live[0], live[1]);
    free(bindings);
    free(probes);
    exit(0);
}

#if MODE == 1
extern void ENTRY(void *, uint64_t, void *, uint64_t,
                  void (*)(void *, uint64_t, uint64_t, uint64_t), void *);
#elif MODE == 2
extern void ENTRY(void *, uint64_t, uint64_t,
                  void (*)(void *, uint64_t, uint64_t), void *);
static void complete_one(void *context, uint64_t elapsed, uint64_t value) {
    complete(context, elapsed, value, 0);
}
#else
#error "Unsupported authored argument shape"
#endif

static uint64_t parse_word(const char *text) {
    char *end;
    errno = 0;
    if (!*text || *text == '-') fail("Expected an unsigned decimal word");
    uintmax_t value = strtoumax(text, &end, 10);
    if (errno || *end || value > UINT64_MAX) fail("Invalid unsigned decimal word");
    return (uint64_t)value;
}

static void *read_file(const char *name, uint64_t *length) {
    FILE *file = fopen(name, "rb");
    if (!file) fail("Cannot open input");
    if (fseek(file, 0, SEEK_END)) fail("Cannot seek input");
    long size = ftell(file);
    if (size < 0 || (uintmax_t)size > SIZE_MAX) fail("Invalid input extent");
    if (fseek(file, 0, SEEK_SET)) fail("Cannot rewind input");
    *length = (uint64_t)size;
    void *data = malloc(size ? (size_t)size : 1);
    if (!data || fread(data, 1, (size_t)size, file) != (size_t)size ||
        fclose(file)) fail("Cannot read complete input");
    return data;
}

int main(int argc, char **argv) {
    uint64_t binding_length;
    if (argc != 5) fail("Usage: binary bindings expected_first expected_second probes_or_rank");
    bindings = read_file(argv[1], &binding_length);
    expected_first = parse_word(argv[2]);
    expected_second = parse_word(argv[3]);
#if MODE == 1
    uint64_t probe_length;
    probes = read_file(argv[4], &probe_length);
    ENTRY(bindings, binding_length, probes, probe_length, complete, NULL);
#else
    ENTRY(bindings, binding_length, parse_word(argv[4]), complete_one, NULL);
#endif
    lang_process_run();
    fail("Returning invocation did not complete");
}
