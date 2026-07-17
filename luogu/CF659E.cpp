//New Reform
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define il inline
il ll read_ll() {ll s = 0, w = 1; char c = getchar(); while (c < '0' || c > '9') {if (c == '-')w = -1; c = getchar();} while (c >= '0' && c <= '9') {s = (s << 1) + (s << 3) + c - 48; c = getchar();} return s * w;}
il void print_ll(ll x) {if (x < 0) {putchar('-'); x = -x;} if (x >= 10)print_ll(x / 10); putchar(x % 10 + 48);}
const ll N = 100010;
ll n, m, ans;
ll f[N];
bool vis[N];
il ll find(ll x) {
	if (x == f[x])return x;
	return f[x] = find(f[x]);
}
int main() {
	n = read_ll(), m = read_ll();
	for (ll i = 1; i <= n; i++)
		f[i] = i;
	for (ll i = 1; i <= m; i++) {
		ll x = read_ll(), y = read_ll();
		ll fx = find(x), fy = find(y);
		if (fx != fy) {
			f[fx] = fy;
			if (vis[x] || vis[y] || vis[fx] || vis[fy])
				vis[x] = vis[y] = vis[fx] = vis[fy] = 1;
		}
		else vis[x] = vis[y] = vis[fx] = vis[fy] = 1;
	}
	for (ll i = 1; i <= n; i++)
		if (find(i) == i && !vis[i])
			ans++;
	print_ll(ans);
	return 0;
}
