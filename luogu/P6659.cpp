//[POI 2019] Najmniejsza wsp¨®lna wielokrotno??
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<int, int>;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define il inline
#define ft first
#define sd second
#define mem(a, b) memset(a, b, sizeof a)
#define debug(x) cerr << #x << '=' << x << ' '
map<ll, pii> ans;
il ll gcd(ll a, ll b) {
	return b ? gcd(b, a % b) : a;
}
il void init() {
	rep(l, 1, 1500000) {
		ll tmp = 1ll * l * (l + 1);
		for (int r = l + 2; ; ++r) {
			tmp /= gcd(tmp, r);
			if (tmp > 1e18 / r) break;
			tmp *= r;
			if (ans.count(tmp) == false)
				ans[tmp] = {l, r};
		}
	}
}
il void solve(ll k) {
	ll l = 1, r = 1e9;
	while (l <= r) {
		ll mid = (l + r) >> 1;
		if (mid * (mid + 1) == k) {
			ans[k] = {mid, mid + 1};
			return;
		}
		if (mid * (mid + 1) > k) r = mid - 1;
		if (mid * (mid + 1) < k) l = mid + 1;
	}
}
int t;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	init();
	cin >> t;
	while (t--) {
		ll n;
		cin >> n;
		if (ans.count(n) == true) {
			cout << ans[n].ft << ' ' << ans[n].sd << '\n';
			continue;
		}
		solve(n);
		if (ans.count(n) == true) {
			cout << ans[n].ft << ' ' << ans[n].sd << '\n';
			continue;
		}
		cout << "NIE\n";
	}
	return 0;
}
