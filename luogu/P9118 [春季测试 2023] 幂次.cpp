#include <bits/stdc++.h>
#define rep(i, a, b) for (auto i = (a), _end_ = (b); (i <= _end_); ++i)
#define per(i, a, b) for (auto i = (a), _end_ = (b); (i >= _end_); --i)
using std::cin; using std::cout;
using ll = long long;
ll n; int k;
ll ans, chongfu;
std::map<ll, bool> mp;
void Insert(ll x) {
	if (!mp[x]) { ++ans; mp[x] = 1; }
}
void Solve() {
	cin >> n >> k;
	if (k == 1) { cout << n; return; }
	for (ll i = 2; i * i * i <= n; ++i) {
		ll tmp = i * i; int m = 2;
		while (tmp <= n / i) {
			tmp *= i; ++m;
			if (m < k) continue;
			if (mp[tmp]) continue;
			if ((ll)sqrtl(tmp) * sqrtl(tmp) == tmp) ++chongfu;
			mp[tmp] = 1; ++ans;
		}
	}
	if (k >= 3) cout << ans + 1;
	else cout << (ll)sqrtl(n) + ans - chongfu;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	int t = 1;
	for (/*cin >> t*/; t--;) {
		Solve();
	}
	return 0;
}
