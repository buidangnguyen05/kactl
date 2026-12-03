# Type one at a time; record anything surprising in the log.
# 1. Machine, OS, limits
uname -a; head -2 /etc/os-release
nproc; lscpu | grep -E 'Model name|MHz|L2|L3'
grep -owE 'avx2|avx512f|bmi2|popcnt' /proc/cpuinfo | sort -u
free -h; df -h ~ /tmp
ulimit -a                  # stack (-s), memory (-v), cpu (-t)
ulimit -s unlimited; ulimit -s  # can we raise the stack?
date                       # same as the contest clock?
# 2. Keyboard, terminal, editor
setxkbmap -query           # wrong layout? setxkbmap us
echo '|\~`{}[]<>^#$@&%'    # type it: does every key work?
ls -a ~; vim --version | head -1   # rc files already there?
# 3. Compilers and languages
g++ --version | head -1; clang++ --version | head -1
echo | g++ -dM -E -x c++ - | grep __cplusplus  # default std
g++ -std=c++20 -x c++ -o /dev/null - <<< 'int main(){}'
g++ -march=native -Q --help=target | grep -E ' -m(arch=|avx2)'
python3 -V; pypy3 -V; java -version; kotlinc -version
python3 -c 'import numpy'  # extra modules? (judge may differ)
# 4. Debugging tools: does ASan report the bug below?
echo 'int main(){int a[2];volatile int i=2;return a[i];}' \
  | g++ -fsanitize=address,undefined -g -x c++ - -o t && ./t
g++ -D_GLIBCXX_DEBUG -x c++ - -o t <<< '#include <vector>
int main(){std::vector<int> v;return v[3];}' && ./t
gdb --version | head -1; valgrind --version
# 5. Your own runs: time and peak memory
/usr/bin/time -v ./a < in 2>&1 | grep -E 'Elap|Max'
time ./a < in              # if GNU time is missing
# 6. Printing (also try the contest's printfile command)
lpstat -p -d; lpq
lpr template.cpp           # team name on it? long lines?
# 7. Every command on PATH
compgen -c | sort -u > cmds.txt; wc -l cmds.txt
# 8. Files: kept until the contest? shared? USB?
ls / /mnt /media ~/Desktop; touch ~/keep-test
