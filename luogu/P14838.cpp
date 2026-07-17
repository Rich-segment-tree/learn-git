// [THUPC 2026 初赛] 序列
#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
int n; ll m;
void YES() { cout << "YES\n"; }
void NO() { cout << "NO\n"; }
void Solve() {
	cin >> n >> m;
	if (n % 2 == 0) { NO(); return; }
	//	for (int i = n; i > 1; i -= 2) {
	//	ll tmp;
	//	for (int j = 62; j >= 0; --j) {
	//	if (m & (1ll << j)) {
	//	if (m == (1ll << j)) tmp = m;
	//	else tmp = (1ll << (j + 1));
	//	break;
	//	}
	//	}
	//	m = tmp - m;
	//	}
	int tot = 0;
	for (int j = 62; j >= 0; --j) {
		if (m == (1ll << j)) {
			if (j % 2 == 0 && tot * 2 + 1 <= n) YES();
			else NO();
			return;
		}
		if (m & (1ll << j))
			m = (1ll << (j + 1)) - m, ++tot;
	}
	NO();
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	int T; cin >> T;
	while (T--) Solve();
	return 0;
}
