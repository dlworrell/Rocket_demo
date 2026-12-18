// SPDX-FileCopyrightText: 2026 Donovan Worrell
// SPDX-License-Identifier: LicenseRef-RocketDemo-NonCommercial-1.0

#include "rocket_buffer.h"
#include "rocket.h"

struct buffer_ctx {
    char *buf;
    size_t cap;
    size_t len;
};

static void buffer_out(char c, void *ctx_ptr) {
    struct buffer_ctx *ctx = (struct buffer_ctx *)ctx_ptr;

    if (ctx->cap != 0 && ctx->len + 1 < ctx->cap) {
        ctx->buf[ctx->len] = c;
    }
    ctx->len++;
}

size_t rocket_render_to_buffer(int height, char *buffer, size_t capacity) {
    if (!buffer && capacity > 0) {
        return 0;
    }

    struct buffer_ctx ctx;
    ctx.buf = buffer;
    ctx.cap = capacity;
    ctx.len = 0;

    rocket_draw(height, buffer_out, &ctx);

    if (capacity > 0) {
        size_t term = (ctx.len < capacity) ? ctx.len : (capacity - 1);
        buffer[term] = '\0';
    }

    return ctx.len;
}
