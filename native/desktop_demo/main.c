// SPDX-FileCopyrightText: 2026 Donovan Worrell
// SPDX-License-Identifier: LicenseRef-RocketDemo-NonCommercial-1.0

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include "../c_core/rocket.h"

static void stdout_out(char c, void *ctx) {
    (void)ctx;
    fputc((unsigned char)c, stdout);
}

int main(int argc, char **argv) {
    int height = 5;

    if (argc > 2) {
        fputs("Usage: rocket_cli [height]\n", stderr);
        return 1;
    }

    if (argc == 2) {
        const char *arg = argv[1];
        char *end = NULL;
        errno = 0;
        long parsed = strtol(arg, &end, 10);
        if (errno != 0 || *arg < '0' || *arg > '9' || *end != '\0' ||
            parsed < ROCKET_MIN_HEIGHT || parsed > ROCKET_MAX_HEIGHT) {
            fputs("Expected a decimal height from 1 to 20.\n", stderr);
            return 1;
        }
        height = (int)parsed; /* Checked against the renderer range above. */
    }

    rocket_draw(height, stdout_out, NULL);
    return fflush(stdout) == EOF || ferror(stdout) ? 1 : 0;
}
