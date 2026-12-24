# SPDX-FileCopyrightText: 2026 Donovan Worrell
# SPDX-License-Identifier: LicenseRef-RocketDemo-NonCommercial-1.0

CC ?= cc
CFLAGS ?= -O2 -std=c11 -Wall -Wextra -pedantic
JAVA ?= java
JAVAC ?= javac
PYTHON ?= python3

all: rocket_cli

rocket_cli: c_core/rocket.c c_core/rocket_buffer.c desktop_demo/main.c c_core/rocket.h c_core/rocket_buffer.h
	$(CC) $(CFLAGS) c_core/rocket.c c_core/rocket_buffer.c desktop_demo/main.c -o rocket_cli

run: rocket_cli
	./rocket_cli 5

# Builds and runs both test programs. Needs Python 3 and a JDK.
check: rocket_cli ../tests/rocket_buffer_test.c ../tests/check_rocket.py ../java/src/rocketdemo/RocketDemo.java
	mkdir -p ../build/java
	$(CC) $(CFLAGS) -UNDEBUG -Ic_core c_core/rocket.c c_core/rocket_buffer.c ../tests/rocket_buffer_test.c -o ../build/rocket_buffer_test
	../build/rocket_buffer_test
	$(JAVAC) -d ../build/java ../java/src/rocketdemo/RocketDemo.java
	$(PYTHON) ../tests/check_rocket.py ./rocket_cli ../build/java --java $(JAVA)

clean:
	rm -f rocket_cli ../build/rocket_buffer_test

.PHONY: all run check clean
