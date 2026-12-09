#!/bin/bash

if [ $# -ne 2 ]; then
    echo "Error 2 args required"
    exit 1
fi

filesdir=$1
searchstr=$2

if [ ! -d "$filesdir" ]; then
    echo "Error - not a directory"
    exit 1
fi

files=$(find "$filesdir" -type f | wc -l)
lines=$(grep -rh "$searchstr" "$filesdir" | wc -l)

echo "The number of files are $files and the number of matching lines are $lines"