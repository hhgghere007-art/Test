#!/data/data/com.termux/files/usr/bin/bash
set -e
cd "$(dirname "$0")"

echo "=== FreeFirePanel build ==="
command -v clang   >/dev/null || { echo "missing clang:  pkg install clang";   exit 1; }
command -v cmake   >/dev/null || { echo "missing cmake:  pkg install cmake";   exit 1; }
command -v gradle  >/dev/null || { echo "missing gradle: pkg install gradle";  exit 1; }

if [ -z "$ANDROID_HOME" ] || [ -z "$ANDROID_NDK_HOME" ]; then
    echo "ERROR: set ANDROID_HOME and ANDROID_NDK_HOME"
    echo "  See README.md (Build section)."
    exit 1
fi

echo "Building APK via gradle..."
gradle :app:assembleDebug
echo "Done. APK: app/build/outputs/apk/debug/app-debug.apk"
