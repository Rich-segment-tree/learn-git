#include <bits/stdc++.h>
using ll = long long;
using std::cin; using std::cout;
using std::max; using std::min; using std::swap;
const int MAXN = 1e5 + 10;
int n; ll m;
std::vector<ll> v1, v2;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	for (int i = 1; i <= n; ++i) {
		ll x, y; cin >> x >> y;
		v1.emplace_back(x);
		v2.emplace_back(x + y);
	}
	std::sort(v1.begin(), v1.end());
	std::sort(v2.begin(), v2.end());
	ll twocost = v2[0];
	ll sum = 0, ge = 0;
	ll ans = 0;
	ans = max(ans, m / twocost * 2);
	for (int x : v1) {
		sum += x;
		++ge;
		if (sum > m) break;
		ans = max(ans, ge + (m - sum) / twocost * 2);
	}
	cout << ans;
	return 0;
}
