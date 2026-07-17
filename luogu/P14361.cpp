#include <bits/stdc++.h>
using ll = long long;
using std::cin;
using std::cout;
using std::max;
using std::min;
using std::swap;
const int MAXN = 1e5 + 5;

int n;
struct Node {
	int mx, cmx, mn;
	int depa1, depa2, depa3;
	int w;
	bool operator < (const Node &oth) const {
		return oth.w < w;
	}
} a[MAXN];
void Init() {
	memset(a, 0, sizeof a);
}
void Solve() {
	cin >> n;
	int ans = 0;
	for (int i = 1; i <= n; ++i) {
		int x, y, z;
		cin >> x >> y >> z;
		a[i].mx = max({x, y, z});
		if (x == a[i].mx) {
			a[i].depa1 = 1;
			a[i].cmx = max(y, z);
			if (y == a[i].cmx)
				a[i].depa2 = 2, a[i].depa3 = 3;
			else a[i].depa2 = 3, a[i].depa3 = 2;
		}
		if (y == a[i].mx) {
			a[i].cmx = max(x, z);
			a[i].depa1 = 2;
			if (x == a[i].cmx)
				a[i].depa2 = 1, a[i].depa3 = 3;
			else a[i].depa2 = 3, a[i].depa3 = 1;
		}
		if (z == a[i].mx) {
			a[i].cmx = max(x, y);
			a[i].depa1 = 3;
			if (x == a[i].cmx)
				a[i].depa2 = 1, a[i].depa3 = 2;
			else a[i].depa2 = 2, a[i].depa3 = 1;
		}
		a[i].w = a[i].mx - a[i].cmx;
	}
	std::priority_queue<Node> q[4];
	for (int i = 1; i <= n; ++i) {
		q[a[i].depa1].push(a[i]);
		ans += a[i].mx;
	}
	for (int i = 1; i <= 3; ++i) {
		if ((int)q[i].size() <= n / 2) continue;
		int t = q[i].size() - (n / 2);
		while (t--) {
			Node tmp = q[i].top(); q[i].pop();
			ans -= tmp.w;
		}
	}
	cout << ans << '\n';
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	int t; cin >> t;
	while (t--) {
		Init();
		Solve();
	}
	return 0;
}
