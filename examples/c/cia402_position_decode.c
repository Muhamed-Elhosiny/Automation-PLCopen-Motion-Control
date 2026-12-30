/*
 * Portable decoding of little-endian 32-bit position feedback.
 * Standalone regression example; synthetic vectors, no hardware access.
 * Build: cc -std=c99 -Wall -Wextra -Werror cia402_position_decode.c -o position_decode
 */
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <inttypes.h>

/* Decode a four-byte CiA 402 actual-position payload (0x6064).
 * Transport framing and object/type validation belong to the caller.
 * Return 0 on invalid input; leave output unchanged.
 */
static int decode_position(const uint8_t *bytes, size_t length, int32_t *out)
{
    uint32_t raw;
    int64_t signed_value;
    if (bytes == NULL || out == NULL || length != 4u)
        return 0;

    raw = (uint32_t)bytes[0]
        | ((uint32_t)bytes[1] << 8)
        | ((uint32_t)bytes[2] << 16)
        | ((uint32_t)bytes[3] << 24);

    /* Avoid implementation-defined conversion of out-of-range unsigned values. */
    signed_value = (int64_t)raw;
    if (raw > (uint32_t)INT32_MAX)
        signed_value -= INT64_C(4294967296);
    *out = (int32_t)signed_value;
    return 1;
}

int main(void)
{
    static const struct {
        uint8_t bytes[4];
        int32_t expected;
    } tests[] = {
        {{0x00, 0x00, 0x00, 0x00}, 0},
        {{0x23, 0x01, 0x00, 0x00}, 291},
        {{0xBF, 0x00, 0x00, 0x00}, 191},
        {{0xFF, 0xFF, 0xFF, 0xFF}, -1},
        {{0x00, 0x00, 0x00, 0x80}, INT32_MIN},
        {{0xFF, 0xFF, 0xFF, 0x7F}, INT32_MAX},
        {{0x00, 0x01, 0x00, 0x00}, 256}
    };
    size_t i;
    int32_t actual = 0;
    for (i = 0; i < sizeof tests / sizeof tests[0]; ++i) {
        if (!decode_position(tests[i].bytes, 4u, &actual)
            || actual != tests[i].expected) {
            fprintf(stderr, "Vector %zu failed: %" PRId32 "\n", i, actual);
            return 1;
        }
    }
    actual = 42;
    if (decode_position(tests[0].bytes, 3u, &actual) || actual != 42
        || decode_position(NULL, 4u, &actual)
        || decode_position(tests[0].bytes, 4u, NULL))
        return 1;

    puts("Position decoding regression vectors passed.");
    return 0;
}

/* Engineering boundary: decoded counts are not engineering units.
 * Apply verified scaling and reference offsets separately. Do not infer
 * direction, following error or motion completion from a single sample.
 * Byte order describes transport representation, not reversed bit numbering.
 */
