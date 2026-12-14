#!/bin/sh
# prio.sh <file.cpp> <0xADDR> [N]  (docs/c2_tools.md)
R="$(cd "$(dirname "$0")/../.." && pwd)"
exec "$R/venv/bin/python" "$R/Scripts/c2/c2.py" prio "$@"
