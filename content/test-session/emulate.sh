# Judge-like limits: 8 MiB stack, 256 MiB memory (KiB units)
(ulimit -s 8192 -v 262144; ./a < in)
# CPU time per test file (bash builtin, works without GNU time)
for f in *.in; do (TIMEFORMAT="%U s $f"
  time ./a < $f > /dev/null); done
# Stress test against a brute force; stops at the first diff
for i in $(seq 1000); do python3 gen.py $i > in
  ./a < in > o1; ./brute < in > o2
  cmp -s o1 o2 || { echo "diff on seed $i"; cat in; break; }
done
# Interactive: connect solution and interactor in a loop.
# Exit status and stderr come from the interactor.
mkfifo f; ./a < f | ./interactor > f; echo $?; rm f
