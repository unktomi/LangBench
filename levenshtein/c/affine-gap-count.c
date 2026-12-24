/*
 * Affine-gap edit paths: minimum cost and number of optimal operation strings.
 *
 * Usage: affine-gap-count MATCH MISMATCH OPEN EXTEND SPLIT [TOKEN...]
 * The first SPLIT tokens form the left sequence; the rest form the right.
 * All arguments are unsigned decimal integers, with no sign or whitespace.
 * Costs are at most 1,000,000; each sequence has at most 4,096 tokens.
 * Tokens may use the entire uint64_t range. Counts are modulo 1,000,000,007.
 *
 * Pair consumes both heads and resets the previous-operation state. Delete
 * consumes a left head; Insert consumes a right head. A gap costs EXTEND only
 * when the immediately preceding operation has the same gap direction; it
 * otherwise costs OPEN. Delete followed by Insert (and the reverse) is legal
 * and opens a new gap. A gap of length k costs OPEN + (k - 1) * EXTEND.
 *
 * Iterative suffix dynamic programming uses two rows and three states.
 * Output: cost ways. Exit status: 0 success, 1 allocation failure, 2 malformed input.
 */

#include <inttypes.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define COUNT_MODULUS UINT64_C(1000000007)
#define MAX_COST UINT64_C(1000000)
#define MAX_LENGTH ((size_t)4096)
#define MAX_TOKENS ((size_t)8192)

enum Previous {
    PREVIOUS_PAIR = 0,
    PREVIOUS_DELETE = 1,
    PREVIOUS_INSERT = 2,
    PREVIOUS_COUNT = 3
};

typedef struct {
    uint64_t cost;
    uint64_t ways;
} Score;

typedef struct {
    const uint64_t *left;
    const uint64_t *right;
    size_t left_length;
    size_t right_length;
    uint64_t match_cost;
    uint64_t mismatch_cost;
    uint64_t open_cost;
    uint64_t extend_cost;
} Problem;

/* Each candidate represents a disjoint set of operation strings. */
static Score choose_score(Score first, Score second)
{
    if (first.cost < second.cost) {
        return first;
    }
    if (second.cost < first.cost) {
        return second;
    }
    first.ways = (first.ways + second.ways) % COUNT_MODULUS;
    return first;
}

static Score add_cost(Score suffix, uint64_t cost)
{
    /* Every accepted path costs at most 8192 * 1000000, so this cannot wrap.
     * This function is called only for valid transitions, never for infinity.
     */
    suffix.cost += cost;
    return suffix;
}


/* Suffix DP. next[j,state] describes (left_index + 1, j, state), and
 * current[j,state] describes (left_index, j, state). Filling right to left
 * makes the insertion successor current[j + 1, PREVIOUS_INSERT] available.
 * Runtime is O((left_length + 1) * (right_length + 1)); storage is two rows.
 */
static int solve_dp(const Problem *problem, Score *answer)
{
    const size_t entries = (problem->right_length + 1) * PREVIOUS_COUNT;
    Score *next = malloc(entries * sizeof *next);
    Score *current = malloc(entries * sizeof *current);

    if (next == NULL || current == NULL) {
        free(next);
        free(current);
        return 0;
    }

    for (size_t left_index = problem->left_length;; --left_index) {
        for (size_t right_index = problem->right_length;; --right_index) {
            const size_t here = right_index * PREVIOUS_COUNT;
            for (int state = PREVIOUS_PAIR; state < PREVIOUS_COUNT; ++state) {
                Score best = {UINT64_MAX, UINT64_C(0)};

                if (left_index == problem->left_length &&
                    right_index == problem->right_length) {
                    best = (Score){UINT64_C(0), UINT64_C(1)};
                } else {
                    if (left_index < problem->left_length &&
                        right_index < problem->right_length) {
                        const uint64_t cost =
                            problem->left[left_index] ==
                                    problem->right[right_index]
                                ? problem->match_cost : problem->mismatch_cost;
                        const Score suffix =
                            next[here + PREVIOUS_COUNT + PREVIOUS_PAIR];
                        best = choose_score(best, add_cost(suffix, cost));
                    }
                    if (left_index < problem->left_length) {
                        const uint64_t cost = state == PREVIOUS_DELETE
                            ? problem->extend_cost : problem->open_cost;
                        const Score suffix = next[here + PREVIOUS_DELETE];
                        best = choose_score(best, add_cost(suffix, cost));
                    }
                    if (right_index < problem->right_length) {
                        const uint64_t cost = state == PREVIOUS_INSERT
                            ? problem->extend_cost : problem->open_cost;
                        const Score suffix =
                            current[here + PREVIOUS_COUNT + PREVIOUS_INSERT];
                        best = choose_score(best, add_cost(suffix, cost));
                    }
                }
                current[here + (size_t)state] = best;
            }
            if (right_index == 0) {
                break;
            }
        }
        if (left_index == 0) {
            *answer = current[PREVIOUS_PAIR];
            break;
        }
        {
            Score *temporary = next;
            next = current;
            current = temporary;
        }
    }

    free(next);
    free(current);
    return 1;
}


static int parse_decimal(const char *text, uint64_t *result)
{
    uint64_t value = UINT64_C(0);
    const unsigned char *cursor = (const unsigned char *)text;

    if (*cursor == '\0') {
        return 0;
    }
    for (; *cursor != '\0'; ++cursor) {
        uint64_t digit;
        if (*cursor < (unsigned char)'0' || *cursor > (unsigned char)'9') {
            return 0;
        }
        digit = (uint64_t)(*cursor - (unsigned char)'0');
        if (value > (UINT64_MAX - digit) / UINT64_C(10)) {
            return 0;
        }
        value = value * UINT64_C(10) + digit;
    }
    *result = value;
    return 1;
}

static int usage(void)
{
    fputs("usage: affine-gap-count MATCH MISMATCH OPEN EXTEND SPLIT [TOKEN...]\n"
          "All arguments must be unsigned decimal integers; costs <= 1000000; "
          "each sequence length <= 4096; tokens <= UINT64_MAX.\n", stderr);
    return 2;
}

int main(int argc, char **argv)
{
    uint64_t fields[5];
    uint64_t *tokens;
    size_t total;
    size_t split;
    Problem problem;
    Score answer;

    if (argc < 6) {
        return usage();
    }
    total = (size_t)(argc - 6);
    if (total > MAX_TOKENS) {
        return usage();
    }
    for (size_t index = 0; index < 5; ++index) {
        if (!parse_decimal(argv[index + 1], &fields[index])) {
            return usage();
        }
    }
    for (size_t index = 0; index < 4; ++index) {
        if (fields[index] > MAX_COST) {
            return usage();
        }
    }
    if (fields[4] > total || fields[4] > MAX_LENGTH) {
        return usage();
    }
    split = (size_t)fields[4];
    if (total - split > MAX_LENGTH) {
        return usage();
    }

    /* Allocate one element even for empty input, so tokens + split is valid. */
    tokens = malloc((total == 0 ? 1 : total) * sizeof *tokens);
    if (tokens == NULL) {
        fputs("affine-gap-count: allocation failure\n", stderr);
        return 1;
    }
    for (size_t index = 0; index < total; ++index) {
        if (!parse_decimal(argv[index + 6], &tokens[index])) {
            free(tokens);
            return usage();
        }
    }


    problem = (Problem){tokens, tokens + split, split, total - split,
                        fields[0], fields[1], fields[2], fields[3]};
    if (!solve_dp(&problem, &answer)) {
        fputs("affine-gap-count: allocation failure\n", stderr);
        free(tokens);
        return 1;
    }

    printf("%" PRIu64 " %" PRIu64 "\n", answer.cost, answer.ways);
    free(tokens);
    return 0;
}
