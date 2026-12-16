#!/bin/sh
set -eu
if [ "$2" = fail ]; then
    printf 'receipt unavailable' >&2
    exit 1
fi

printf '%s\n' "$1"
awk '{ total += $1 } END { printf "%.0f\n\n", total }'
