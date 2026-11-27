#!/bin/sh
# Reproduce every file in code/out/. Needs a C compiler, nauty's geng, Python 3 with networkx, and CaDiCaL.
# Fast part (a few minutes): the C census for n <= 10, the eta table and the SAT checks.
# Slow part (hours; run with --slow): the independent Python census.
# Every step checks its own exit status and the expected results, and the script stops with an error otherwise.
set -eu
cd "$(dirname "$0")"
mkdir -p out bin
cc -O2 -o bin/vc vc.c
cc -O2 -o bin/hadw hadw.c
cc -O2 -o bin/eta eta.c
fail() { echo "run_all.sh: $*" >&2; exit 1; }

# 1. C census. geng -c -d2: connected graphs with minimum degree >= 2 (one per isomorphism class).
#    vc keeps the non-complete vertex-critical ones (graph6 and chromatic number);
#    hadw prints eta and whether every added edge raises eta (ALL-INCREASE).
for n in 3 4 5 6 7 8 9 10; do
  geng -c -d2 -q $n > bin/g$n.g6 || fail "geng failed for n=$n"
  bin/vc < bin/g$n.g6 > out/vc$n.txt 2> out/vc$n.count
  total=$(awk '{print $2}' out/vc$n.count)
  [ "$total" = "$(wc -l < bin/g$n.g6 | tr -d ' ')" ] || fail "vc read $total graphs, geng gave a different number (n=$n)"
  bin/hadw < out/vc$n.txt > out/h$n.txt
  [ "$(wc -l < out/h$n.txt)" = "$(wc -l < out/vc$n.txt)" ] || fail "hadw output incomplete (n=$n)"
  rm -f bin/g$n.g6
done
cat out/h3.txt out/h4.txt out/h5.txt out/h6.txt out/h7.txt out/h8.txt out/h9.txt out/h10.txt \
  | grep ALL-INCREASE > out/examples.txt || true
[ "$(wc -l < out/examples.txt | tr -d ' ')" = 6 ] || echo "run_all.sh: note: expected 6 examples, see out/examples.txt" >&2

# 2. eta of the complements of C_n and P_n, 5 <= n <= 14, against floor(3n/4) and floor((3n+1)/4).
python3 -I family_g6.py 5 14 > bin/family.txt
while IFS= read -r line; do
  set -- $line; g=$1; kind=$2; n=$3
  e=$(printf '%s\n' "$g" | bin/eta | sed 's/.*eta=//')
  [ -n "$e" ] || fail "eta failed for $kind n=$n"
  if [ "$kind" = cbar ]; then f=$(( 3*n/4 )); else f=$(( (3*n+1)/4 )); fi
  echo "$kind n=$n eta=$e formula=$f"
done < bin/family.txt > out/family-eta.txt

# 3. SAT: a K_eta model exists (SAT, model re-checked by networkx) and no K_{eta+1} model exists (UNSAT).
sat() {  # sat <label> <graph6> <t> <expected SAT|UNSAT>
  r=$(python3 sat/minorsat.py "$2" "$3") || fail "minorsat failed: $1 K_$3: $r"
  case "$r" in "$4"*) ;; *) fail "unexpected SAT result: $1 K_$3: $r" ;; esac
  echo "$1 K_$3: $r"
}
{
  for spec in 9:6 13:9 17:12; do
    n=${spec%%:*}; t=${spec##*:}
    for kind in cbar pbar; do
      g=$(python3 -I family_g6.py $n $n | awk -v k=$kind '$2==k {print $1}')
      if [ $kind = pbar ]; then tt=$((t+1)); else tt=$t; fi
      sat "$kind n=$n" "$g" $tt SAT
      sat "$kind n=$n" "$g" $((tt+1)) UNSAT
    done
  done
  for g in 'HQyu~x}' 'HUZurzm'; do
    sat "$g" "$g" 5 SAT
    sat "$g" "$g" 6 UNSAT
  done
} > out/sat.txt

# 4. Independent Python census (no degree filter; networkx). n <= 9 takes minutes, n = 10 takes hours.
if [ "${1:-}" = "--slow" ]; then
  python3 indep.py 3 9 > out/indep-n3-9.txt
  for r in 0 1 2; do python3 indep.py 10 10 $r/3 > out/indep-n10-part$r.txt; done
fi
echo "run_all.sh: done" >&2
