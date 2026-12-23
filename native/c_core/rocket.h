// SPDX-FileCopyrightText: 2026 Donovan Worrell
// SPDX-License-Identifier: LicenseRef-RocketDemo-NonCommercial-1.0

#ifndef ROCKET_H
#define ROCKET_H

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*rocket_output_fn)(char c, void *ctx);

enum { ROCKET_MIN_HEIGHT = 1, ROCKET_MAX_HEIGHT = 20 };

/* Invalid height or NULL output callback produces no output. */
void rocket_draw(int height, rocket_output_fn out, void *ctx);

#ifdef __cplusplus
}
#endif

#endif
