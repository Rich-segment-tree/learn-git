#include <bits/stdc++.h>
using ll = long long;
using std::cin; using std::cout; using std::cerr;
using std::max; using std::min; using std::swap;

const int MAXN = 2e6 + 10;
int n, m;
int a[MAXN];
struct Que {
	int x, id, f;
};
std::vector<Que> ask[MAXN];
int ans[MAXN];
struct BIT {
	int t[MAXN];
	void Add(int p, int v) {
		for (; p <= n; p += (p & -p))
			t[p] += v;
	}
	int Query(int p) {
		int res = 0;
		for (; p; p -= (p & -p))
			res += t[p];
		return res;
	}
} T;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	for (int i = 1; i <= n; ++i) cin >> a[i];
	for (int i = 1; i <= m; ++i) {
		int l, r, x; cin >> l >> r >> x;
		if (1 <= l - 1) ask[l - 1].push_back({x, i, -1});
		ask[r].push_back({x, i, 1});
	}
	for (int i = 1; i <= n; ++i) {
		T.Add(a[i], 1);
		for (auto tmp : ask[i]) {
			int x = tmp.x, id = tmp.id, f = tmp.f;
			if (f == 1) ans[id] += T.Query(x);
			else ans[id] -= T.Query(x);
		}
	}
	for (int i = 1; i <= m; ++i) cout << ans[i] << '\n';
	return 0;
}
