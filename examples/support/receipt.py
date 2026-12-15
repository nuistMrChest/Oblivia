"""Small line-oriented program called by 11_external.obl."""

import sys

label, mode = sys.argv[1:]
if mode == "fail":
    sys.stderr.write("receipt unavailable")
    sys.exit(1)

lines = sys.stdin.read().splitlines()
print(label)
print(sum(int(value) for value in lines))
print("")  # An empty output line becomes an empty string.
