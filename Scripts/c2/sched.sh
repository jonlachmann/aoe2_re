#!/bin/sh
# sched.sh <file.cpp> <0xADDR> [flags]  (docs/c2_tools.md)
R="$(cd "$(dirname "$0")/../.." && pwd)"
exec "$R/venv/bin/python" "$R/Scripts/c2/c2.py" sched "$@"
