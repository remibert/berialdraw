#!/usr/bin/env bash
# Build pyberialdraw with CMake for several Python versions.
# Usage: build_pyberialdraw.sh [version ...]   (default: 3.14 3.11 3.15 3.10 3.12 3.13)
# Build trees (and modules) go outside the repository, in $BD_BUILD_ROOT (default: /tmp/berialdraw/pybuild).
set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(dirname "$SCRIPT_DIR")"
BUILD_ROOT="${BD_BUILD_ROOT:-${TMPDIR:-/tmp}/berialdraw/pybuild}"

if [ $# -gt 0 ]; then
	VERSIONS=("$@")
else
	VERSIONS=(3.14 3.11 3.15 3.10 3.12 3.13)
fi

for V in "${VERSIONS[@]}"; do
	BUILD_DIR="$BUILD_ROOT/py$V"
	echo "=== Python $V ==="

	# Configure for this Python version
	cmake -S "$ROOT_DIR" -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE=Release -DBD_PYTHON_VERSION="$V"

	# Build only the Python module
	cmake --build "$BUILD_DIR" --config Release --target pyberialdraw --parallel

	# Show where the module (named with its Python ABI tag) has been produced
	find "$BUILD_DIR" -type f \( -name "pyberialdraw*.pyd" -o -name "pyberialdraw*.so" \)
done
