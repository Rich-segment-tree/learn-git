#include <bits/stdc++.h>
using namespace std;
int cnt, ans, d1, d2, d3, x, y, z, l, r, X, Y, Z, tot, tmpp[5];
struct node {
	int x, y, z, tot;
} a, b;
void dfs(int x, int y, int z) {
	tot = 0;
	while (1) {
		d1 = y - x, d2 = z - y;
		if (d1 == d2) break;
		if (d1 > d2) d3 = (d1 - 1) / d2, tot += d3, y -= d3 * d2, z -= d3 * d2;
		else d3 = (d2 - 1) / d1, tot += d3, x += d3 * d1, y += d3 * d1;
	}
	if (a.x || a.y) b = node{x, y, z, tot};
	else a = node{x, y, z, tot};
}
inline void Swap() {
	swap(x, X), swap(y, Y), swap(z, Z);
	swap(a.x, b.x), swap(a.y, b.y), swap(a.z, b.z), swap(a.tot, b.tot);
}
inline bool check(int t, int x, int y, int z, int X, int Y, int Z) {
	tot = t;
	while (tot) {
		d1 = y - x, d2 = z - y;
		if (d1 == d2) break;
		if (d1 > d2) d3 = min((d1 - 1) / d2, tot), tot -= d3, y -= d3 * d2, z -= d3 * d2;
		else d3 = min((d2 - 1) / d1, tot), tot -= d3, x += d3 * d1, y += d3 * d1;
	}
	tot = t;
	while (tot) {
		d1 = Y - X, d2 = Z - Y;
		if (d1 == d2) break;
		if (d1 > d2) d3 = min((d1 - 1) / d2, tot), tot -= d3, Y -= d3 * d2, Z -= d3 * d2;
		else d3 = min((d2 - 1) / d1, tot), tot -= d3, X += d3 * d1, Y += d3 * d1;
	}
	return X == x && Y == y && Z == z;
}
int main() {
	for (int i = 1; i <= 3; i++) cin >> tmpp[i];
	sort(tmpp + 1, tmpp + 4);
	x = tmpp[1], y = tmpp[2], z = tmpp[3];
	for (int i = 1; i <= 3; i++) cin >> tmpp[i];
	sort(tmpp + 1, tmpp + 4);
	X = tmpp[1], Y = tmpp[2], Z = tmpp[3];
	dfs(x, y, z);
	dfs(X, Y, Z);
	if (a.x != b.x || a.y != b.y || a.z != b.z) {
		cout << "NO";
		return 0;
	}
	if (a.tot < b.tot) Swap();
	ans = tot = a.tot - b.tot;
	while (tot) {
		d1 = y - x, d2 = z - y;
		if (d1 == d2) break;
		if (d1 > d2) d3 = min((d1 - 1) / d2, tot), tot -= d3, y -= d3 * d2, z -= d3 * d2;
		else d3 = min((d2 - 1) / d1, tot), tot -= d3, x += d3 * d1, y += d3 * d1;
	}
	l = 0, r = b.tot;
	while (l <= r) {
		int mid = l + r >> 1;
		if (check(mid, x, y, z, X, Y, Z)) cnt = mid, r = mid - 1;
		else l = mid + 1;
	}
	cout << "YES\n" << ans + cnt * 2;
	return 0;
}
