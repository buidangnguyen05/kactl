#include "../utilities/template.h"

typedef vector<ll> vl;
namespace ignore {
#include "../../content/number-theory/ModPow.h"
}
ll modpow(ll a, ll e);
#include "../../content/numerical/PolyInverse.h"
ll modpow(ll a, ll e) {
	if (e == 0) return 1;
	ll x = modpow(a * a % mod, e >> 1);
	return e & 1 ? x * a % mod : x;
}

int main() {
	mt19937 rng(1);
	rep(it,0,3000) {
		int m = rng() % 40 + 1, n = rng() % 70 + 1;
		vl a(m);
		for (ll &x : a) x = rng() % mod;
		if (!a[0]) a[0] = 1;
		vl b = polyInv(a, n);
		assert(sz(b) == n);
		rep(i,0,n) {
			ll s = 0;
			rep(j,0,min(i + 1, m)) s = (s + a[j] * b[i - j]) % mod;
			assert(s == (i == 0));
		}
	}
	vl a(1 << 18);
	for (ll &x : a) x = rng() % mod;
	a[0] = 5;
	vl b = polyInv(a, 1 << 18), c = conv(a, b);
	rep(i,0,1 << 18) assert(c[i] == (i == 0));
	cout << "Tests passed!" << endl;
}
