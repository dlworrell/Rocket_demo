# ASCII Rocket Demo

A small cross-platform demo that draws a static ASCII rocket. The original Java renderer is by Donovan Worrell. The native version separates the pattern renderer from its output adapters: a C command-line tool and a SwiftUI interface.

## Quick start on Capy

The cloud setup builds the C and Java renderers on a fresh checkout and rebuilds them when a restored checkout has moved to a different commit. On every boot it quietly runs the C demo once as a smoke check. No server starts, and no secrets are required.

| Named command | What it does |
| --- | --- |
| `demo` | Print the default rocket to the terminal. |
| `build` | Recompile both renderers after editing the source. |
| `test` | Check Java/C parity, all 20 CLI sizes, nine invalid inputs, and the C buffer adapter. |

See the [setup guide](docs/capy-setup.md) for troubleshooting and snapshot verification.

## Demo output

Running `./native/rocket_cli 5` prints this frame and exits:

```text
     /**\
    //**\\
   ///**\\\
  ////**\\\\
 /////**\\\\\
+=*=*=*=*=*=*+
|../\..../\..|
|./\/\../\/\.|
|/\/\/\/\/\/\|
|\/\/\/\/\/\/|
|.\/\/..\/\/.|
|..\/....\/..|
+=*=*=*=*=*=*+
|\/\/\/\/\/\/|
|.\/\/..\/\/.|
|..\/....\/..|
|../\..../\..|
|./\/\../\/\.|
|/\/\/\/\/\/\|
+=*=*=*=*=*=*+
     /**\
    //**\\
   ///**\\\
  ////**\\\\
 /////**\\\\\
```

## Build and run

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

With Python 3 and a JDK, run both tests from the repository root:

```sh
make -C native check
```

Or with CMake:

```sh
cmake -S native -B native/build
cmake --build native/build
ctest --test-dir native/build --output-on-failure
```

`tests/rocket_buffer_test.c` checks the buffer renderer. `tests/check_rocket.py`
checks that the C program matches the Java original and refuses bad input.
CMake leaves out the second test, with a warning, if Python or the JDK is missing.

## License

Donovan Worrell retains copyright. The files marked with the license identifier
are available for noncommercial use and study under the [license terms](LICENSE).
