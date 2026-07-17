//【模板】高精度乘法 | A*B Problem 升级版
#include <bits/stdc++.h>
using db = double;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define il inline
const int N = 3e6 + 10;
const double pi = std::acos(-1.0);
using cpd = std::complex<db>;
char sa[N], sb[N];
int n = 1, lena, lenb, res[N];
cpd a[N], b[N], omg[N], inv[N];
il void init() {
	rep(i, 0, n - 1) {
		omg[i] = cpd(cos(2.0 * i * pi / n), sin(2.0 * i * pi / n));
		inv[i] = conj(omg[i]);
	}
}
void FFT(cpd *a, cpd *omg) {
	int lim = 0;
	while ((1 << lim) < n) ++lim;
	rep(i, 0, n - 1) {
		int t = 0;
		rep(j, 0, lim - 1)
		if ((i >> j) & 1)
			t |= (1 << (lim - j - 1));
		if (i < t) std::swap(a[i], a[t]);
	}
	for (int l = 2; l <= n; l *= 2) {
		int m = l / 2;
		for (cpd *p = a; p != a + n; p += l)
			rep(i, 0, m - 1) {
			cpd t = omg[n / l * i] * p[i + m];
			p[i + m] = p[i] - t;
			p[i] += t;
		}
	}
}
int main() {
	freopen("1.in", "r", stdin);
	freopen("1.out", "w", stdout);
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	std::cin >> sa >> sb;
	lena = strlen(sa), lenb = strlen(sb);
	while (n < lena + lenb) n = (n << 1);
	rep(i, 0, lena - 1) a[i].real(sa[lena - i - 1] - '0');
	rep(i, 0, lenb - 1) b[i].real(sb[lenb - i - 1] - '0');
	init();
	FFT(a, omg);
	FFT(b, omg);
	rep(i, 0, n - 1) a[i] *= b[i];
	FFT(a, inv);
	rep(i, 0, n - 1) {
		res[i] += floor(a[i].real() / n + 0.5);
		res[i + 1] += res[i] / 10;
		res[i] %= 10;
	}
	for (int i = res[lena + lenb - 1] ? lena + lenb - 1 : lena + lenb - 2; i >= 0; i--)
		std::cout << (char)('0' + res[i]);
	return 0;
}
