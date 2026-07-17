// [TJOI2008] 彩灯
#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
const int MN = 50;
ll a[MN + 5], cnt;
void Insert(ll x) {
	for (int i = MN; i >= 0; --i) {
		if (x & (1ll << i)) {
			if (a[i] == 0) { a[i] = x; ++cnt; return; }
			else x ^= a[i];
		}
	}
}
int n, m;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	for (int i = 1; i <= m; ++i) {
		char s[MN + 5];
		memset(s, 0, sizeof s);
		cin >> s;
		ll x = 0;
		for (int i = 0; s[i]; ++i) {
			if (s[i] == 'O') x = x << 1 | 1;
			else x = x << 1;
		}
		Insert(x);
	}
	cout << (1ll << cnt) % 2008;
	return 0;
}
