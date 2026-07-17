#include <bits/stdc++.h>
#define rep(i, a, b) for (auto i = (a), _end_ = (b); (i <= _end_); ++i)
#define per(i, a, b) for (auto i = (a), _end_ = (b); (i >= _end_); --i)
using std::cin; using std::cout;
using ll = long long;
ll Gcd(ll a, ll b) {
	for (; b; a %= b, std::swap(a, b)) {}
	return a;
}
const int MAXN = 1e5 + 5;
int n; ll m;
ll a[MAXN];
ll b[MAXN];
void Solve() {
	memset(a, 0, sizeof a);
	memset(b, 0, sizeof b);
	cin >> n >> m;
	for (int i = 1; i < n; ++i) cin >> a[i];
	int pos;
	for (int i = 1; i < n; ++i) {
		if (a[i] != a[i + 1]) {
			pos = i + 1;
			b[i + 1] = Gcd(a[i], a[i + 1]);
			break;
		}
	}
	for (int i = pos; i < n; ++i) {
		if (a[i] % b[i] != 0) { cout << "-1\n"; return; }
		b[i + 1] = a[i] / b[i];
	}
	for (int i = pos - 1; i >= 1; --i) {
		if (a[i] % b[i + 1] != 0) { cout << "-1\n"; return; }
		b[i] = a[i] / b[i + 1];
	}
	for (int i = 1; i <= n; ++i) if (b[i] > m) { cout << "-1\n"; return; }
	for (int i = 1; i <= n; ++i) cout << b[i] << ' ';
	cout << '\n';
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	int t = 1;
	for (cin >> t; t--;) {
		Solve();
	}
	return 0;
}
