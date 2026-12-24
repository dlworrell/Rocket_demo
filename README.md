# ASCII Rocket Demo

A small cross-platform demo that draws a static ASCII rocket. The original Java renderer is by Donovan Worrell. The native version separates the pattern renderer from its output adapters: a C command-line tool and a SwiftUI interface.

## Build and run

On a Capy cloud machine, run the named `demo` command to print the rocket. See [Capy setup and demo output](docs/capy-setup.md) for the startup behavior, tests, and expected frame.

**Java** (JDK):

```sh
mkdir -p build/java
javac -d build/java java/src/rocketdemo/RocketDemo.java
java -cp build/java rocketdemo.RocketDemo
```

**C** (C11 compiler and Make):

```sh
make -C native
./native/rocket_cli 5
```

See the [native guide](native/README.md) for CMake, Windows, and Apple setup. The SwiftUI files require an Xcode app target; this repository does not include an Xcode project.

## How it works

The positive size parameter rounds up to an even number. The default 5 becomes 6 and prints 25 LF-terminated rows (345 bytes). Outer loops select rows; inner loops repeat the spaces, slashes, stars, and dots that form the outline and body. The C renderer emits each character through a callback, so it does not depend on a terminal or a GUI.

The console programs print one frame; they do not animate a launch. The C CLI and renderer accept sizes 1–20, the same range as the SwiftUI slider. The CLI rejects invalid inputs. Java uses a fixed size.

## Verification

From the repository root, after building the Java class and C CLI:

```sh
python3 tests/check_rocket.py ./native/rocket_cli build/java
cc -std=c11 -Wall -Wextra -pedantic -I native/c_core \
  native/c_core/rocket.c native/c_core/rocket_buffer.c \
  tests/rocket_buffer_test.c -o build/rocket_buffer_test
./build/rocket_buffer_test
```

## License

Donovan Worrell retains copyright. The files marked with the license identifier
are available for noncommercial use and study under the [license terms](LICENSE).
