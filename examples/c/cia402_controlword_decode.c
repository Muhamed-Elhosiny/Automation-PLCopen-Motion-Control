/* Offline CiA 402 command classification; no hardware access.
 * Build: cc -std=c99 -Wall -Wextra -Werror cia402_controlword_decode.c -o cw
 * Run: ./cw
 * Classification does not establish a valid state transition or safe motion.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

enum command {
    OTHER, DISABLE_VOLTAGE, QUICK_STOP, SHUTDOWN,
    SWITCH_ON_OR_DISABLE_OPERATION, ENABLE_OPERATION, FAULT_RESET_EDGE
};

static enum command classify(uint16_t previous, uint16_t current)
{
    /* Fault reset is edge-sensitive. Mode-specific bits are not decoded. */
    if (!(previous & 0x0080u) && (current & 0x0080u))
        return FAULT_RESET_EDGE;
    if (current & 0x0080u)
        return OTHER; /* Held reset: do not infer a new command. */
    if ((current & 0x0082u) == 0x0000u)
        return DISABLE_VOLTAGE;
    if ((current & 0x0086u) == 0x0002u)
        return QUICK_STOP;
    if ((current & 0x0087u) == 0x0006u)
        return SHUTDOWN;
    if ((current & 0x008fu) == 0x0007u)
        return SWITCH_ON_OR_DISABLE_OPERATION;
    if ((current & 0x008fu) == 0x000fu)
        return ENABLE_OPERATION;
    return OTHER;
}

int main(void)
{
    static const struct {
        uint16_t previous, current;
        enum command expected;
    } tests[] = {
        {0x0000, 0x0000, DISABLE_VOLTAGE},
        {0x000f, 0x0002, QUICK_STOP},
        {0x0000, 0x0006, SHUTDOWN},
        {0x0006, 0x0007, SWITCH_ON_OR_DISABLE_OPERATION},
        {0x000f, 0x0007, SWITCH_ON_OR_DISABLE_OPERATION},
        {0x0007, 0x000f, ENABLE_OPERATION},
        {0x0007, 0x001f, ENABLE_OPERATION},
        {0x0000, 0x0080, FAULT_RESET_EDGE},
        {0x0080, 0x0080, OTHER},
        {0x0080, 0x0000, DISABLE_VOLTAGE},
        {0x0000, 0x0004, DISABLE_VOLTAGE},
        {0x0000, 0x0003, QUICK_STOP}
    };
    size_t i;
    for (i = 0; i < sizeof tests / sizeof tests[0]; ++i) {
        if (classify(tests[i].previous, tests[i].current) != tests[i].expected) {
            fprintf(stderr, "Failed vector %zu\n", i);
            return EXIT_FAILURE;
        }
    }
    printf("Passed %zu synthetic vectors\n", i);
    return EXIT_SUCCESS;
}

/* Engineering boundary:
 * A command pattern is not proof of drive acceptance. Correlate with
 * statusword state, operating mode, feedback and application interlocks.
 * 0x0007 has state-dependent meaning. Fault reset acceptance is also
 * state-dependent. This classifier is not a safety function or a drive
 * command generator and does not implement a full state machine.
 */
