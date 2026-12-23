# SPDX-FileCopyrightText: 2026 Donovan Worrell
# SPDX-License-Identifier: LicenseRef-RocketDemo-NonCommercial-1.0

CC ?= cc
CFLAGS ?= -O2 -std=c11 -Wall -Wextra -pedantic

all: rocket_cli

rocket_cli: c_core/rocket.c c_core/rocket_buffer.c desktop_demo/main.c c_core/rocket.h c_core/rocket_buffer.h
	$(CC) $(CFLAGS) c_core/rocket.c c_core/rocket_buffer.c desktop_demo/main.c -o rocket_cli

run: rocket_cli
	./rocket_cli 5

clean:
	rm -f rocket_cli
