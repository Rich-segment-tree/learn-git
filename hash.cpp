#include "headers/basic.h"
const ull Base[2] = {257, 277};
const ull Mod[2] = {ull(1e18) + 3, ull(1e18) + 9};
ull Hash(const str &s, int flag) {
	ull res = 0;
	int len = s.size();
	rep(i, 0, len - 1)
	res = (res * Base[flag] + s[i]);
	return res;
}
ull ha[10];
// ull x = ha[r] - ha[l - 1] * Qpow(base, r - l + 1);