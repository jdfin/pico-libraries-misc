#include <cstdint>
#include <cstdio>
//
#include "pico/stdlib.h"
//
#include "misc/stdio_extra.h"

// Waits (forever) for a USB serial terminal, then reads lines and echoes
// each one back. A line ends at CR or LF; CR+LF counts as one terminator.

static constexpr int line_max = 128;

int main()
{
    stdiox_wait_usb(-1);

    printf("\nstdio_extra_test: type a line, it is echoed back\n");

    char line[line_max];
    int len = 0;
    int prev = 0;

    while (true) {
        int c = getchar();

        // LF right after CR is the second half of a CR+LF terminator
        if (c == '\n' && prev == '\r') {
            prev = c;
            continue;
        }
        prev = c;

        if (c == '\r' || c == '\n') {
            line[len] = '\0';
            printf("\n[%s]\n", line);
            len = 0;
        } else if (len < line_max - 1) {
            line[len++] = (char)c;
            putchar(c); // echo as typed
        }
    }
}
