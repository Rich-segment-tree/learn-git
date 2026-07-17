#include "headers/basic.h"
const int MAXN = 10;
int n;
ll a[MAXN];
int blo, bl[MAXN], l[MAXN], r[MAXN];
int L(int x) {
	return blo * (x - 1) + 1;
}
int R(int x) {
	return min(n, x * blo);
}
int Main() {
	cin >> n;
	blo = sqrt(n);
	rep(i, 1, n) bl[i] = (i - 1) / blo + 1;
	rep(i, 1, bl[n]) {
		l[i] = blo * (i - 1) + 1;
		r[i] = min(n, i * blo);
	}
	return 0;
}