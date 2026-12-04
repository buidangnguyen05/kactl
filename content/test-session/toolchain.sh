g++ --version | head -1; clang++ --version | head -1
echo | g++ -dM -E -x c++ - | grep __cplusplus  # default std
g++ -std=c++20 -x c++ -o /dev/null - <<< 'int main(){}'
g++ -march=native -Q --help=target | grep -E ' -m(arch=|avx2)'
python3 -V; pypy3 -V; java -version; kotlinc -version
python3 -c 'import numpy'  # extra modules? (judge may differ)
