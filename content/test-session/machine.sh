uname -a; head -2 /etc/os-release
nproc; lscpu | grep -E 'Model name|MHz|L2|L3'
grep -owE 'avx2|avx512f|bmi2|popcnt' /proc/cpuinfo | sort -u
free -h; df -h ~ /tmp
ulimit -a                  # stack (-s), memory (-v), cpu (-t)
ulimit -s unlimited; ulimit -s  # can we raise the stack?
ulimit -Hs                 # hard limit for the stack
date                       # same as the contest clock?
compgen -c | sort -u > cmds.txt; wc -l cmds.txt  # all commands
ls / /mnt /media           # USB stick, shared folders?
