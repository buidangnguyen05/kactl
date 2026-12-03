// Compile-time/memory burner. Raise K until the compile fails.
// Local g++ 13: K=8 ~4 s 0.4 GB, K=64 ~24 s 2.1 GB
#include <bits/stdc++.h>
using namespace std;
#ifndef K
#define K 8
#endif
template<int I> constexpr array<int, 1 << 17> mk() {
	array<int, 1 << 17> a{}; // 1 << 17: constexpr loop limit
	for (int i = 0; i < (1 << 17); i++) a[i] = i ^ I;
	return a;
}
template<int I> constexpr auto A = mk<I>();
template<size_t... I> int sum(index_sequence<I...>) {
	return (A<I>[I] + ...);
}
int main() { return sum(make_index_sequence<K>()) == 1; }
