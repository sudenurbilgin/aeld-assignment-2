#!/bin/bash

if [ $# -ne 2 ]; then
    echo "Error: Two arguments are required"
    exit 1
fi

writefile=$1
writestr=$2

directory=$(dirname "$writefile")

mkdir -p "$directory"

echo "$writestr" > "$writefile"

if [ $? -ne 0 ]; then
    echo "Error: Could not create file"
    exit 1
fi