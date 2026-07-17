// [PA 2021] Mopadulo
#include <bits/stdc++.h>
using ll = long long;
using std::cin; using std::cout;
const int MAXN = 3e5 + 5, mod = 1e9 + 7;
int n;
int s[MAXN]; int s2[MAXN];
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
struct Sgt {
	int t[MAXN << 2];
	void Add(int p, int l, int r, int x, int v) {
		if (l == r) {
			t[p] = (ll)(t[p] + v) % mod;
			return;
		}
		if (x <= mid) Add(lson, x, v);
		else Add(rson, x, v);
		t[p] = (ll)(t[ls] + t[rs]) % mod;
	}
	int Query(int p, int l, int r, int x, int y) {
//	cout <<"here";
		if (x > y) return 0;
		if (x <= l && r <= y) return t[p];
		if (y <= mid) return Query(lson, x, y);
		if (x > mid) return Query(rson, x, y);
		return (ll)(Query(lson, x, y) + Query(rson, x, y)) % mod;
	}
} T1, T2;
ll dp[MAXN];
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	for (int i = 1; i <= n; ++i) {
		int a; cin >> a;
		s[i] = (ll)(s[i - 1] + a) % mod;
		s2[i] = s[i];
	}
	std::sort(s2 + 1, s2 + n + 1);
	int len = std::unique(s2 + 1, s2 + n + 1) - s2 - 1;
	for (int i = 1; i <= n; ++i) {
		int p = std::lower_bound(s2 + 1, s2 + len + 1, s[i]) - s2;
		int p1 = std::upper_bound(s2 + 1, s2 + len + 1, s[i]) - s2;
		if (s[i] % 2 == 0) {
			dp[i] = 1;
			dp[i] += T1.Query(1, 1, len, 1, p) + T2.Query(1, 1, len, p1, len);
		}
		else {
			dp[i] += T1.Query(1, 1, len, p1, len) + T2.Query(1, 1, len, 1, p);
		}
		dp[i] %= mod;
		if (s[i] % 2 == 0) T1.Add(1, 1, len, p, dp[i]);
		else T2.Add(1, 1, len, p, dp[i]);
	}
	cout << dp[n] % mod;
	return 0;
}
