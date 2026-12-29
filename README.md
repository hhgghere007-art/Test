# FreeFirePanel

A modular Android game-modification framework (ESP, aim-assist, magic-bullet
hook) supporting **root** and **non-root** paths. Native layer in C, UI in
Java, overlay rendering via WindowManager + Choreographer.

> Offsets are **not** shipped. Fill `config/offsets.json` for your game build.
> The framework degrades gracefully when offsets are zero or stale.

## Layout

    config/offsets.json      offset & signature table (edit this)
    config/settings.json     user settings (auto-persisted)
    native/                  C engine, JNI bridge, CMake build
    app/                     Android app, overlay, floating menu
    build_termux.sh          Termux build helper

## Root path

    /proc/<pid>/mem  via  mem_engine.c  (pread/pwrite)
    signature scan   via  mem_scan_pattern()
    ARM64 inline hook via hook.c

Requirements: root, `pkg install clang cmake make`.
SELinux: the daemon runs in the app's domain; if `mem_open` fails with EACCES,
run `setenforce 0` or use a permissive domain. Process-name masking is left to
the operator (see `spoof` notes in `config.c`).

## Non-root path

True cross-process memory access is impossible without root on modern Android.
The non-root path therefore degrades to:

  * **Virtual-container mode** — host the game inside a container app
    (Parallel Space / VirtualApp style) that lives in your process. LD_PRELOAD
    then works for the game's native libs because you own the process.
  * **Overlay-only mode** — ESP renders from data you can obtain without
    memory reads (minimal; aim/magic-bullet disabled).

Limitations (documented honestly):
  - Overlay-only: no ESP, no aim assist — the feature set is inert.
  - Container mode: full feature set, but the container must be built and the
    game installed inside it. Detection surface differs.
  - No kernel module in either path unless you build & load one (root only).

## Offset update workflow

1. Dump `libil2cpp.so` from the installed APK.
2. Locate the player-list pointer chain, struct field offsets, and the
   aim/raycast function in IDA/Ghidra.
3. Write them into `config/offsets.json`. Hex strings, e.g. `"0x1A2B3C"`.
4. Reload — no recompile. `config/offsets.json` is read at service start.

## Build (Termux)

    pkg install clang cmake make gradle openjdk-17
    # Android SDK + NDK: install via sdkmanager or Android Studio, then
    #   export ANDROID_HOME=...  ANDROID_NDK_HOME=...
    python ffpanel_gen.py --build

The build script checks for the toolchain and prints exact instructions if
anything is missing.

## Troubleshooting

  * `mem_open: -1`            → no root, or SELinux denies. `setenforce 0`.
  * `findAndOpen: -1`         → game process name wrong. Check `/proc/*/cmdline`.
  * ESP boxes missing         → offsets zero/stale; update `offsets.json`.
  * Overlay not visible       → grant `SYSTEM_ALERT_WINDOW` permission.
  * Build fails at NDK        → set `ANDROID_NDK_HOME` to an r25+ toolchain.
  * `UnsatisfiedLinkError`    → native lib not packaged; rebuild gradle.
