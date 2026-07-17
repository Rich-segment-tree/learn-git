//[BJOI2016] 回转寿司
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define lowbit(x) ((x) & (-(x)))
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define il inline
#define mem(a, b) memset(a, b, sizeof a)
#define debug(x) cerr << #x << '=' << x << ' '
#define FILE(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
const int N = 1e5 + 10;
int n, L, R;
ll s[N], rk[N];
ll t[N];
ll ans;
il void add(int p, int v) {
	while (p <= n + 1) {
		t[p] += v;
		p += lowbit(p);
	}
}
il ll sum(int p) {
	ll res = 0;
	if (p <= 0) return res;
	while (p) {
		res += t[p];
		p -= lowbit(p);
	}
	return res;
}
il ll query(int l, int r) {
	if (l > r) return 0;
	return sum(r) - sum(l - 1);
}
il int find(ll x) {
	return lower_bound(rk + 1, rk + n + 1, x) - rk;
}
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	cin >> n >> L >> R;
	rep(i, 1, n) {
		int x;
		cin >> x;
		s[i] = s[i - 1] + x;
		rk[i] = s[i];
	}
	sort(rk + 1, rk + n + 1 + 1);
	add(find(s[0]), 1);
	//	debug(find(s[0]));
	rep(i, 1, n) {
		ll vl = s[i] - R;
		ll vr = s[i] - L;
		int rl = find(vl), rr = find(vr + 1) - 1;
		ans += query(rl, rr);
		add(find(s[i]), 1);
	}
	cout << ans;
	return 0;
}
