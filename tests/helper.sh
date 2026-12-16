#!/bin/sh
set -eu
case $1 in
    echo) cat ;;
    args)
        shift
        IFS='|'
        printf '%s\n' "$*"
        ;;
    lines) printf 'a\r\n\r\nb' ;;
    fail)
        echo discard
        printf diagnostic >&2
        exit 5
        ;;
    large)
        awk 'BEGIN {for (i=0; i<200000; i++) printf "o"; print ""}'
        awk 'BEGIN {for (i=0; i<200000; i++) printf "e"}' >&2
        wc -c | awk '{print $1}'
        ;;
    close) exec 0<&- ;;
    *) exit 2 ;;
esac
