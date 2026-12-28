#!/usr/bin/env bash
set -e

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$ROOT"

BUILD_DIR="Builds/Release"
EXE_SUFFIX=""
INSTALL_DIR="$HOME/.local/bin"

case "$(uname -s)" in
    MINGW*|MSYS*|CYGWIN*)
        EXE_SUFFIX=".exe"
        if [[ -n "${USERPROFILE:-}" ]]; then
            INSTALL_DIR="$(cygpath -u "$USERPROFILE")/.local/bin"
        fi
        VSWHERE="$(cygpath -u "$(printenv 'ProgramFiles(x86)')/Microsoft Visual Studio/Installer/vswhere.exe")"
        VS_PATH="$("$VSWHERE" -latest -property installationPath | tr -d '\r')"
        VCVARSALL="$VS_PATH\\VC\\Auxiliary\\Build\\vcvarsall.bat"

        echo "Setting up MSVC x64 environment..."
        while IFS='=' read -r key value; do
            key="${key//$'\r'/}"
            value="${value//$'\r'/}"
            if [[ "$key" == "PATH" ]]; then
                export PATH="$(cygpath -up "$value")"
            elif [[ "$key" =~ ^[a-zA-Z_][a-zA-Z0-9_]*$ ]]; then
                export "$key=$value"
            fi
        done < <(cmd.exe //c "call \"$VCVARSALL\" x64 >nul 2>&1 && set")

        export PATH="$(cygpath -u "$VS_PATH")/Common7/IDE/CommonExtensions/Microsoft/CMake/Ninja:$PATH"
        ;;
esac

echo "Configuring cast (Release)..."
cmake -S "$ROOT" -B "$BUILD_DIR" -G Ninja -DCMAKE_BUILD_TYPE=Release -DCAST_SIGN=OFF

echo "Building cast..."
ninja -C "$BUILD_DIR"

echo "Installing cast to $INSTALL_DIR..."
mkdir -p "$INSTALL_DIR"
cp "$BUILD_DIR/cast$EXE_SUFFIX" "$INSTALL_DIR/cast.tmp"
rm -f "$INSTALL_DIR/cast.old"
if [[ -f "$INSTALL_DIR/cast$EXE_SUFFIX" ]]; then
    mv "$INSTALL_DIR/cast$EXE_SUFFIX" "$INSTALL_DIR/cast.old"
fi
mv "$INSTALL_DIR/cast.tmp" "$INSTALL_DIR/cast$EXE_SUFFIX"
rm -f "$INSTALL_DIR/cast.old"
