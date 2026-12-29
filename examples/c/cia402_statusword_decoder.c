/* Offline CiA 402 statusword decoding and regression vectors.
 * Build: cc -std=c99 -Wall -Wextra -Werror cia402_statusword_decoder.c -o decoder
 * Run: ./decoder
 * No hardware access or motion commands. Not a safety function.
 * State masks ignore unrelated status bits; unknown patterns remain unknown.
 */
#include <stdint.h>
#include <stdio.h>
#include <stddef.h>

enum drive_state {
    NOT_READY, SWITCH_ON_DISABLED, READY, SWITCHED_ON,
    OPERATION_ENABLED, QUICK_STOP_ACTIVE, FAULT_REACTION_ACTIVE,
    FAULT, UNKNOWN
};

static enum drive_state decode(uint16_t word)
{
    switch (word & 0x004fu) {
    case 0x0000u: return NOT_READY;
    case 0x0040u: return SWITCH_ON_DISABLED;
    case 0x000fu: return FAULT_REACTION_ACTIVE;
    case 0x0008u: return FAULT;
    default: break;
    }
    switch (word & 0x006fu) {
    case 0x0021u: return READY;
    case 0x0023u: return SWITCHED_ON;
    case 0x0027u: return OPERATION_ENABLED;
    case 0x0007u: return QUICK_STOP_ACTIVE;
    default: return UNKNOWN;
    }
}

int main(void)
{
    /* Synthetic vectors, not captured hardware measurements. */
    static const struct {
        uint16_t word;
        enum drive_state expected;
    } tests[] = {
        {0x0000u, NOT_READY},
        {0x0040u, SWITCH_ON_DISABLED},
        {0x0021u, READY},
        {0x0023u, SWITCHED_ON},
        {0x0027u, OPERATION_ENABLED},
        {0x0007u, QUICK_STOP_ACTIVE},
        {0x000fu, FAULT_REACTION_ACTIVE},
        {0x0008u, FAULT},
        {0x0427u, OPERATION_ENABLED}, /* target-reached bit set */
        {0x00a7u, OPERATION_ENABLED}, /* warning bit set */
        {0x002fu, FAULT_REACTION_ACTIVE},
        {0x0001u, UNKNOWN}
    };
    size_t i;
    for (i = 0; i < sizeof tests / sizeof tests[0]; ++i) {
        if (decode(tests[i].word) != tests[i].expected) {
            fprintf(stderr, "FAIL: statusword 0x%04x\n",
                    (unsigned)tests[i].word);
            return 1;
        }
    }
    printf("PASS: %zu synthetic statusword vectors\n",
           sizeof tests / sizeof tests[0]);
    return 0;
}

/* Integration boundary:
 * Decode only fresh, valid process-image samples. A decoded state is not
 * proof of communication health, safe torque removal, or motion completion.
 * Evaluate mode-specific bits separately and reject stale feedback.
 */
