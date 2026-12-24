#!/bin/zsh
# net_game.sh DATA [CASE...]: whole network games between copies of the native game on this machine, clicked through the menus and played by bots.
# DATA is a data folder of the native game (it holds Game/); every copy plays on a clone of it in build/net_game. The cases run side by side,
# about 70 seconds: lan, loss (joined by address, 10% lost, 80 ms delay), three (the host leaves, the others vote to go on), computer.
# BIN= picks another build of the game. All machines of a game must agree on every update (sync_test.py).
R=$(cd "$(dirname "$0")/.." && pwd); DATA=$1; [ -d "$DATA/Game" ] || { sed -n 2,6p "$0"; exit 2; }; shift
OUT=$R/build/net_game; BIN=${BIN:-$R/build/matched/aoe_native}; mkdir -p "$OUT"
play() {   # TAG SECONDS INPUT
  local d=$OUT/$1; [ -d $d ] || cp -Rc "$DATA" $d
  : > "$OUT/$1.sync.txt"   # nothing of an earlier run may count if this game does not start
  ( cd $d/Game && env -i HOME=$HOME PATH=/usr/bin:/bin SDL_VIDEODRIVER=dummy SDL_AUDIO_DRIVER=dummy AOE_NET_LOG=1 AOE_BOT=1 AOE_TEST_SYNC=$OUT/$1.sync.txt ${=NET} \
    AOE_DATA_DIR=$d AOE_GAME_FOLDER=/nonexistent AOE_QUIT_AFTER=$2 "AOE_INPUT=$3" perl -e 'alarm shift; exec {$ARGV[0]} @ARGV or die $!' $(($2+12)) "$BIN" $R/reference/AOE2.EXE NOSTARTUP > $OUT/$1.log.txt 2>&1 )
  local r=$?; [ $r = 0 ] || echo "$1: exit $r"
}
HOST="3 click 311,290; 4.5 click 540,125; 6 click 600,455;"; GO="17 click 54,498; 19 click 118,568"
JOIN="3 click 311,290; 7 click 540,125; 12 click 580,235; 13 click 600,398; 15 click 54,498"
one() {
  case $1 in
    lan) NET="AOE_NET_PORT=47711"; play lan1 68 "$HOST $GO" & play lan2 68 "$JOIN" & wait; set -- lan1 lan2;;
    loss) NET="AOE_NET_PORT=47712 AOE_NET_LOSS=10 AOE_NET_DELAY=80"; play loss1 68 "$HOST $GO" &
      play loss2 68 "3 click 311,290; 7 click 600,198; 8 text 127.0.0.1; 8.5 click 322,410; 13 click 580,235; 13.5 click 600,398; 16 click 54,498" & wait; set -- loss1 loss2;;
    computer) NET="AOE_NET_PORT=47713"; play computer1 68 "$HOST 15 click 40,144; 16.5 click 80,167; $GO" & play computer2 68 "$JOIN" & wait; set -- computer1 computer2;;
    three) NET="AOE_NET_PORT=47714"; play three1 42 "$HOST $GO" & play three2 70 "$JOIN; 48 click 444,369" &
      play three3 70 "3 click 311,290; 7 click 540,125; 12.5 click 580,235; 13.7 click 600,398; 16 click 54,498; 47 click 444,369" & wait; set -- three2 three3 three1;;
    *) echo "no case $1"; return 1;;
  esac
  local f=(); for t in "$@"; do f+=($OUT/$t.sync.txt); done
  $R/Scripts/sync_test.py $f
}
[ $# -gt 0 ] || set -- lan loss three computer
pids=(); for c in "$@"; do one $c & pids+=($!); done
bad=0; for p in $pids; do wait $p || bad=1; done; [ $bad = 0 ] && echo "net_game: all machines agree"; exit $bad
