#include "headers/basic.h"
const int MAXN = 1.1e7 + 10;
char ch[MAXN], c[MAXN << 1];
int r[MAXN << 1];
int n, ans;
int Manacher() {
	cin >> ch + 1;
	n = std::strlen(ch + 1);
	c[0] = '#';
	rep(i, 1, n) {
		c[2 * i - 1] = ch[i];
		c[2 * i] = '#';
	}
	int bound = 0, center = 0;
	rep(i, 0, n << 1) {
		if (i <= bound) r[i] = std::min(bound - i, r[2 * center - i]);
		while (i - r[i] >= 0 && c[i - r[i]] == c[i + r[i]]) r[i]++;
		if (i + r[i] > bound) bound = i + r[i], center = i;
	}
	rep(i, 1, n << 1) ans = std::max(ans, r[i] - 1);
	cout << ans;
	return 0;
}