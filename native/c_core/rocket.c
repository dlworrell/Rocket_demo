// SPDX-FileCopyrightText: 2026 Donovan Worrell
// SPDX-License-Identifier: LicenseRef-RocketDemo-NonCommercial-1.0

#include "rocket.h"

static void out_str(rocket_output_fn out, void *ctx, const char *s) {
    while (*s) {
        out(*s++, ctx);
    }
}

static void out_repeat_char(rocket_output_fn out, void *ctx, char ch, int count) {
    for (int i = 0; i < count; i++) {
        out(ch, ctx);
    }
}

static void out_repeat_str(rocket_output_fn out, void *ctx, const char *s, int count) {
    for (int i = 0; i < count; i++) {
        out_str(out, ctx, s);
    }
}

static void out_newline(rocket_output_fn out, void *ctx) {
    out('\n', ctx);
}

static int even_height(int h) {
    return (h & 1) ? (h + 1) : h;
}

static void render_nn(int height, rocket_output_fn out, void *ctx) {
    for (int white_space = 1; white_space <= height - 1; white_space++) {
        out_repeat_char(out, ctx, ' ', height - white_space);
        out_repeat_char(out, ctx, '/', white_space);
        out_str(out, ctx, "**");
        out_repeat_char(out, ctx, '\\', white_space);
        out_newline(out, ctx);
    }
}

static void render_vertical(int height, rocket_output_fn out, void *ctx) {
    int half = height / 2;

    for (int core = 1; core <= half; core++) {
        out('|', ctx);
        out_repeat_char(out, ctx, '.', half - core);
        out_repeat_str(out, ctx, "/\\", core);
        out_repeat_char(out, ctx, '.', half - core);
        out_repeat_char(out, ctx, '.', half - core);
        out_repeat_str(out, ctx, "/\\", core);
        out_repeat_char(out, ctx, '.', half - core);
        out('|', ctx);
        out_newline(out, ctx);
    }
}

static void render_inverted(int height, rocket_output_fn out, void *ctx) {
    int half = height / 2;

    for (int core = 1; core <= half; core++) {
        out('|', ctx);
        out_repeat_char(out, ctx, '.', core - 1);
        for (int n = half; n >= core; n--) {
            out_str(out, ctx, "\\/");
        }
        out_repeat_char(out, ctx, '.', core - 1);
        out_repeat_char(out, ctx, '.', core - 1);
        for (int n = half; n >= core; n--) {
            out_str(out, ctx, "\\/");
        }
        out_repeat_char(out, ctx, '.', core - 1);
        out('|', ctx);
        out_newline(out, ctx);
    }
}

static void render_line(int height, rocket_output_fn out, void *ctx) {
    out('+', ctx);
    for (int i = 0; i < height; i++) {
        out_str(out, ctx, "=*");
    }
    out('+', ctx);
    out_newline(out, ctx);
}

void rocket_draw(int height, rocket_output_fn out, void *ctx) {
    if (height < ROCKET_MIN_HEIGHT || height > ROCKET_MAX_HEIGHT || !out) {
        return;
    }
    int h = even_height(height);

    render_nn(h, out, ctx);
    render_line(h, out, ctx);

    render_vertical(h, out, ctx);
    render_inverted(h, out, ctx);
    render_line(h, out, ctx);

    render_inverted(h, out, ctx);
    render_vertical(h, out, ctx);
    render_line(h, out, ctx);

    render_nn(h, out, ctx);
}
