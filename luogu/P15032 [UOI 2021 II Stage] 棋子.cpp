#include <bits/stdc++.h>
#include <cstdlib>
using std::cin; using std::cout;
using ll = long long;
int n;
ll x, a, ans;
ll Gcd(ll a, ll b) {
	for (; b; a %= b, std::swap(a, b)) {}
	return a;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> x >> a;
	ans = std::abs(x - a);
	for (int i = 2; i <= n; ++i) {
		cin >> a;
		ans = Gcd(ans, std::abs(x - a));
	}
	cout << ans;
	return 0;
}
