//[CSP-J 2023] һԪ���η���
#include <bits/stdc++.h>
using namespace std;
#define mem(a, b) memset(a, b, sizeof a)
#define debug(x) cerr << #x << '=' << x << ' '
#define FILE(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
int t, m, a, b, c;
inline void yuefen(int &a, int &b) {
	int gcdd = __gcd(a, b);
	a /= gcdd, b /= gcdd;
	if (b < 0) b = -b, a = -a;
}
inline void Solve() {
	cin >> a >> b >> c;
	if (a < 0) a = -a, b = -b, c = -c;
	int delta = b * b - 4 * a * c;
	if (delta < 0) {
		cout << "NO\n";
		return;
	}
	if (delta == 0) {
		double tmp = -b / 2.0 / a;
		if (tmp == int(tmp)) {
			cout << int(tmp) << '\n';
			return;
		}
		int aa = 2 * a, bb = -b;
		yuefen(bb, aa);
		cout << bb << '/' << aa << '\n';
		return;
	}
	int aa = 2 * a, bb = -b;
	int xishu = 1, aaa = 2 * a;
	for (int i = 1000; i >= 2; --i) if (delta % (i * i) == 0)delta /= (i * i), xishu *= i;
	if (delta == 1) {
		bb = bb + abs(xishu);
		yuefen(bb, aa);
		cout << bb;
		if (aa != 1) cout << "/" << aa;
		cout << '\n';
		return;
	}
	yuefen(bb, aa);
	if (bb != 0) {
		cout << bb;
		if (aa != 1)
			cout << "/" << aa;
		cout << "+";
	}
	yuefen(xishu, aaa);
	if (xishu == 1) {
		cout << "sqrt(" << delta << ")";
		if (aaa != 1) cout << "/" << aaa;
		cout << '\n';
		return;
	}
	cout << xishu << "*sqrt(" << delta << ")";
	if (aaa != 1) cout << "/" << aaa;
	cout << '\n';
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin >> t >> m;
	while (t--) Solve();
	return 0;
}
