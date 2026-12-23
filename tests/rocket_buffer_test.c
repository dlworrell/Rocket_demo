// SPDX-FileCopyrightText: 2026 Donovan Worrell
// SPDX-License-Identifier: LicenseRef-RocketDemo-NonCommercial-1.0

#include "rocket_buffer.h"
#include "rocket.h"

#include <assert.h>
#include <stddef.h>

int main(void) {
    char text[346];
    assert(rocket_render_to_buffer(5, text, sizeof text) == 345);
    assert(text[345] == '\0');
    assert(rocket_render_to_buffer(6, NULL, 0) == 345);

    char short_text[] = {'?', '?', '?'};
    assert(rocket_render_to_buffer(5, short_text, 2) == 345);
    assert(short_text[0] == text[0]);
    assert(short_text[1] == '\0');
    assert(short_text[2] == '?');

    assert(rocket_render_to_buffer(0, text, sizeof text) == 0);
    assert(text[0] == '\0');
    assert(rocket_render_to_buffer(ROCKET_MAX_HEIGHT + 1, NULL, 0) == 0);
    assert(rocket_render_to_buffer(5, NULL, 1) == 0);
    rocket_draw(5, NULL, NULL);
    return 0;
}
