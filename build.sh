#!/bin/bash

if [ ! -f "$(realpath $1)" ]; then
    echo
    echo "Fatal: solution does not exist..."
    echo "Usage: ./build.sh day*/solution.c"
    exit 1
fi

echo "Building AoC 2026 solution"

cd ${PWD}
gcc "$(realpath $1)" -o result.out
echo "Result: $(./result.out)"
