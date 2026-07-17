#include <bits/stdc++.h>
using ll = __int128;
using std::cin;
using std::cout;
using std::min;
using std::max;
using std::swap;

int L, R;
const int MAXN = 1e5 * 20;
ll ans;
struct Edge {
	int u, v;
	ll w;
	bool operator < (const Edge &oth) const {
		return w < oth.w;
	}
} e[MAXN];
int cnt;
int fa[MAXN];
int Find(int x) { return (x == fa[x] ? x : fa[x] = Find(fa[x])); }
bool Merge(int x, int y) {
	x = Find(x), y = Find(y);
	if (x == y) return false;
	fa[y] = x;
	return true;
}
void Kruskal() {
	for (int i = L; i <= R; ++i) fa[i] = i;
	std::sort(e + 1, e + cnt + 1);
	int tot = 0;
	for (int i = 1; i <= cnt; ++i) {
		if (Merge(e[i].u, e[i].v)) {
			ans += e[i].w;
			++tot;
			if (tot == R - L + 1 - 1) break;
		}
	}
	//	cout << ans << '\n';
}
void Write(ll x) {
	if (x < 0) cout << '-', x = -x;
	if (x >= 10) Write(x / 10);
	cout << char(x % 10 + '0');
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> L >> R;
	for (int gcd = 1; gcd <= R; ++gcd) {
		int begin = (L - 1) / gcd * gcd + gcd;
		for (int i = begin; i <= R; i += gcd) {
			e[++cnt] = {i, begin, (ll)i / gcd * begin};
		}
	}
	Kruskal();
	Write(ans);
	return 0;
}
