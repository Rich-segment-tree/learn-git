//营救
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define il inline
il ll r() {ll s = 0, w = 1; char c = getchar(); while (c < '0' || c > '9') {if (c == '-')w = -1; c = getchar();} while (c >= '0' && c <= '9') {s = (s << 1) + (s << 3) + c - 48; c = getchar();} return s * w;}
il void p(ll x) {if (x < 0) {putchar('-'); x = -x;} if (x >= 10)p(x / 10); putchar(x % 10 + 48);}
ll const M = 20010;
ll n, m, s, t, a[M];
struct Edge {
	ll u, v, w;
} e[M];
il bool cmp(Edge x, Edge y) {
	return x.w < y.w;
}
il ll find(ll x) {
	if (a[x] == 0)return x;
	a[x] = find(a[x]);
	return a[x];
}
int main() {
	n = r(), m = r(), s = r(), t = r();
	for (ll i = 1; i <= m; i++)
		e[i].u = r(), e[i].v = r(), e[i].w = r();
	sort(e + 1, e + m + 1, cmp);
	for (ll i = 1; i <= m; i++) {
		ll U = find(e[i].u), V = find(e[i].v);
		if (U != V)
			a[V] = U;
		if (find(s) == find(t)) {
			p(e[i].w);
			return 0;
		}
	}
	return 1;
}
