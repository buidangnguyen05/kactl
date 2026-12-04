# ASan + UBSan: must print a report, not just crash
echo 'int main(){int a[2];volatile int i=2;return a[i];}' \
  | g++ -fsanitize=address,undefined -g -x c++ - -o t && ./t
# Debug STL: must abort with "out-of-bounds index"
g++ -D_GLIBCXX_DEBUG -x c++ - -o t <<< '#include <vector>
int main(){std::vector<int> v;return v[3];}' && ./t
gdb --version | head -1; valgrind --version
/usr/bin/time -v ./a < in 2>&1 | grep -E 'Elap|Max'
time ./a < in              # if GNU time is missing
