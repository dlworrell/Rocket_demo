// SPDX-FileCopyrightText: 2026 Donovan Worrell
// SPDX-License-Identifier: LicenseRef-RocketDemo-NonCommercial-1.0

#ifndef ROCKET_BUFFER_H
#define ROCKET_BUFFER_H

#include <stddef.h>

/* Returns required bytes excluding NUL; truncates safely and NUL-terminates
 * if capacity > 0. Invalid height yields an empty result. NULL buffer is
 * allowed only at capacity 0 for a size query. */
size_t rocket_render_to_buffer(int height, char *buffer, size_t capacity);

#endif
