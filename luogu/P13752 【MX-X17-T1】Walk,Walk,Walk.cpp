#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;

const int MAXN = 1e5 + 5;
int n, sx, sy, tx, ty;
int t[MAXN], k[MAXN];
int ans;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	for (int i = 1; i <= n; ++i) cin >> t[i] >> k[i];
	cin >> sx >> sy >> tx >> ty;
	for (int i = 1; i <= n; ++i) {
		if (t[i] == 1 && std::min(sx, tx) <= k[i] && k[i] <= std::max(sx, tx)) ++ans;
		else if (t[i] == 2 && std::min(sy, ty) <= k[i] && k[i] <= std::max(sy, ty)) ++ans;
	}
	cout << ans;
	return 0;
}
