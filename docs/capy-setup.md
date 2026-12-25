# Capy setup and demo output

[.capy/setup.json](../.capy/setup.json) defines the repository's cloud setup on `main`. The project settings select a small Linux machine (1 vCPU, 4 GB RAM) and enable snapshots. The base image supplies Make, a C11 compiler, JDK 21 and Python 3; there are no packages to download, project secrets to supply, or services to start.

| When | What runs |
| --- | --- |
| Fresh checkout (initialize) | Force-build the C CLI with Make, then compile the Java renderer into `build/java`. |
| Restored checkout whose commit changed (refresh) | Repeat the build so the binaries match the checked-out source. |
| Every boot (smoke) | Run `./native/rocket_cli 5` with stdout discarded. Success is exit code zero within five seconds, not a listening port. |

## On-demand commands

- **build** recompiles both renderers. Run it again after editing sources.
- **test** builds both renderers, checks default Java/C output parity, row geometry at all 20 CLI sizes and nine invalid inputs, then compiles and runs the C buffer test.
- **demo** prints the size-5 C frame to the terminal and exits. Outside Capy, use the [build and verification commands](../README.md#build-and-run).

If startup fails, run **build** to see compiler diagnostics, then **demo** and **test** to distinguish an execution failure from an output mismatch.

## Expected demo output

Size 5 rounds up to 6. Both programs print the same 25 lines (345 bytes with LF line endings):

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

## Initial snapshot verification

Before these scripts were moved into Git, project Setup v1 was tested against `0035e62`. The fresh-machine test build passed in 27 seconds, including the startup check and secret scrub. Only then was the production snapshot built and activated (21 seconds). A restore from that artifact was not independently tested.

Local measurements: initialization took 6.26 seconds, refresh 0.89 seconds, and the test command 1.54 seconds. Peak reported RSS was below 90 MiB and the workspace grew by 48 KiB. These are observations, not performance thresholds.

For future Setup changes, test-build a throwaway snapshot from the proposed Git ref before merging. A test snapshot never replaces the active artifact.
