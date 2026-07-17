#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;

const int MAXN = 1e6 + 5;
int n, q; ll vg, vw, vc;
struct Rain {
	ll pos, t, id;
	ll p1, p2;
};
Rain r[MAXN << 1];
ll s[MAXN];
std::vector<ll> lsh;
ll t[MAXN << 1];
void Add(int pos, ll x, int n = lsh.size()) {
	for (int i = pos; i <= n; i += (i & -i))
		t[i] = std::max(t[i], x);
}
ll Query(int pos) {
	ll res = 0;
	for (int i = pos; i; i -= (i & -i))
		res = std::max(res, t[i]);
	return res;
}
ll dp[MAXN << 1];
ll ans[MAXN << 1];
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> q >> vg >> vw >> vc;
	for (int i = 1; i <= n; ++i) {
		ll x, y; cin >> x >> y;
		r[i] = {y * vw + x * vg, y, 0};
	}
	for (int i = 1; i <= q; ++i) {
		cin >> s[i];
		r[i + n] = {s[i] * vg, 0, i};
	}
	for (int i = 1; i <= n + q; ++i) {
		r[i].p1 = -r[i].pos - vc * r[i].t;
		r[i].p2 = r[i].pos - vc * r[i].t;
		lsh.push_back(r[i].p2);
	}
	std::sort(lsh.begin(), lsh.end());
	lsh.erase(std::unique(lsh.begin(), lsh.end()), lsh.end());
	for (int i = 1; i <= n + q; ++i) {
		r[i].p2 = std::lower_bound(lsh.begin(), lsh.end(), r[i].p2) - lsh.begin() + 1;
	}
	std::sort(r + 1, r + n + q + 1, [](Rain &a, Rain &b) {
		if (a.p1 != b.p1) return a.p1 < b.p1;
		return a.p2 < b.p2;
	});
	for (int i = 1; i <= n + q; ++i) {
		dp[i] = Query(r[i].p2) + 1;
		if (r[i].id == 0) Add(r[i].p2, dp[i]);
		if (r[i].id) ans[r[i].id] = dp[i];
	}
	for (int i = 1; i <= q; ++i)
		cout << ans[i] - 1 << "\n";
	return 0;
}
