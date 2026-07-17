#include <bits/stdc++.h>
#define rep(i, a, b) for (auto i = (a), _end_ = (b); (i <= _end_); ++i)
#define per(i, a, b) for (auto i = (a), _end_ = (b); (i >= _end_); --i)
using std::cin; using std::cout;
using ll = long long;

const int MAXN = 1e5 + 5;
int pri[] = {0, 2, 3, 5, 7, 11, 13, 17, 19, 23, 29};
int n, a;
int pre[11][MAXN];
ll ans;
std::bitset<MAXN> odd[11], even[11];
void Solve() {
	cin >> n;
	rep (i, 1, n) {
		cin >> a;
		for (int j = 1; j <= 10; ++j) {
			while (a % pri[j] == 0) {
				a /= pri[j];
				++pre[j][i];
			}
		}
	}
	for (int i = 1; i <= 10; ++i) {
		for (int j = 1; j <= n; ++j) {
			pre[i][j] += pre[i][j - 1];
		}
		even[i][0] = 1;
	}
	rep (i, 1, n) {
		std::bitset<MAXN> res;
		res.set();
		for (int j = 1; j <= 10; ++j) {
			if (pre[j][i] % 2 == 1) {
				res &= odd[j];
			}
			else {
				res &= even[j];
			}
		}
		ans += res.count();
		// if (res.count()) {
		// 	for (int j = 0; j <= i; ++j) {
		// 		if (res[j]) cout << j << ' ' << i << '\n';
		// 	}
		// }
		for (int j = 1; j <= 10; ++j) {
			if (pre[j][i] % 2 == 1) {
				odd[j][i] = 1;
			}
			else {
				even[j][i] = 1;
			}
		}

	}
	cout << ans;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	int t = 1;
	for (/*cin >> t*/; t--;) {
		Solve();
	}
	return 0;
}
