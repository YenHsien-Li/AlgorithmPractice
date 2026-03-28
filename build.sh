#!/usr/bin/env bash

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

CONFIGURE_PRESET="${CMAKE_CONFIGURE_PRESET:-default}"
BUILD_PRESET="${CMAKE_BUILD_PRESET:-default}"

cd "$SCRIPT_DIR"

cmake --preset "$CONFIGURE_PRESET"
cmake --build --preset "$BUILD_PRESET"
