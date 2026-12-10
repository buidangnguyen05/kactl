/**
 * Author: Bui Dang Nguyen
 * Date: 2026-12-10
 * License: CC0
 * Source: folklore (Newton iteration)
 * Description: Returns the first $n$ coefficients of $1/a(x)$ modulo the NTT prime.
 * Requires $a[0] \neq 0$. Uses $b \gets b(2 - ab) \bmod x^{2k}$.
 * Time: O(n \log n)
 * Status: stress-tested
 */
#pragma once

#include "NumberTheoreticTransform.h"

vl polyInv(const vl &a, int n) {
	vl b{modpow(a[0], mod - 2)};
	for (int k = 1; k < n; k *= 2) {
		vl c(a.begin(), a.begin() + min(sz(a), 2 * k));
		c = conv(c, conv(b, b)), c.resize(2 * k), b.resize(2 * k);
		rep(i,0,2*k) b[i] = (2 * b[i] - c[i] + mod) % mod;
	}
	b.resize(n);
	return b;
}
