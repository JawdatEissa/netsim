# Convenience wrapper around CMake (full build is CMake-based).
BUILD_TYPE ?= Release

.PHONY: all clean test

all:
	cmake -S . -B build -DCMAKE_BUILD_TYPE=$(BUILD_TYPE)
	cmake --build build --parallel

test: all
	ctest --test-dir build --output-on-failure

clean:
	rm -rf build
