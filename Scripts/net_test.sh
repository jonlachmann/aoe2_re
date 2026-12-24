#!/bin/sh
# net_test.sh: the native build's DirectPlay over sockets by itself, under the thread and the address sanitizer
R=$(cd "$(dirname "$0")/.." && pwd); B=$R/build/net_test; mkdir -p "$B"
one() {
  ${CC:-clang++} -std=c++98 -w -g -O1 -fsanitize=$1 -I"$R/Source" "$R/Source/platform/net.cpp" "$R/Source/host/net_test.cpp" -o "$B/$1" || return 1
  "$B/$1" > "$B/$1.log" 2>&1; r=$?; echo "== $1: exit $r"; cat "$B/$1.log"; return $r
}
one thread && one address
