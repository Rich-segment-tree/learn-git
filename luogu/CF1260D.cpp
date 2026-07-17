//A Game with Traps
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define il inline
il ll re() {ll s = 0, w = 1; char c = getchar(); while (c < '0' || c > '9') {if (c == '-')w = -1; c = getchar();} while (c >= '0' && c <= '9') {s = (s << 1) + (s << 3) + c - 48; c = getchar();} return s * w;}
il void p(ll x) {if (x < 0) {putchar('-'); x = -x;} if (x >= 10)p(x / 10); putchar(x % 10 + 48);}
const ll N = 200010;
ll m, n, k, t;
ll a[N], l[N], r[N], d[N], vi[N];
il bool check(ll x) {
	ll jd = a[x];
	for (ll i = 1; i <= k; i++)
		if (d[i] > jd)
			vi[l[i]]++,
			vi[r[i] + 1]--;
	ll sum = 0;
	for (ll i = 1; i <= n + 1; i++) {
		vi[i] = vi[i] + vi[i - 1];
		if (vi[i] != 0)
			sum += 3;
		else
			sum += 1;
	}
	if (sum <= t)
		return 1;
	return 0;
}
il bool cmp(ll x, ll y) {
	return x > y;
}
int main() {
	m = re(), n = re(), k = re(), t = re();
	for (int i = 1; i <= m; i++)
		a[i] = re();
	for (int i = 1; i <= k; i++)
		l[i] = re(), r[i] = re(), d[i] = re();
	sort(a + 1, a + m + 1, cmp);
	ll le = 0, rr = m + 1, mid;
	while (le < rr) {
		mid = (le + rr) >> 1;
		memset(vi, 0, sizeof(vi));
		if (check(mid))
			le = mid + 1;
		else
			rr = mid;
	}
	p(max(rr - 1, 0ll));
	return 0;
}
