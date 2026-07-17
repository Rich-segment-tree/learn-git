//Minimum Width
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define il inline
il ll r() {ll s = 0, w = 1; char c = getchar(); while (c < '0' || c > '9') {if (c == '-')w = -1; c = getchar();} while (c >= '0' && c <= '9') {s = (s << 1) + (s << 3) + c - 48; c = getchar();} return s * w;}
il void p(ll x) {if (x < 0) {putchar('-'); x = -x;} if (x >= 10)p(x / 10); putchar(x % 10 + 48);}
const ll N = 200010;
ll n, m;
ll a[N];
il bool check(ll x) {
	ll now = a[1], cnt = 1;
	for (ll i = 2; i <= n; i++) {
		if (now + 1 + a[i] > x) {
			cnt++;
			now = a[i];
		}
		else
			now += a[i] + 1;
	}
	return cnt <= m;
}
int main() {
	n = r();
	m = r();
	ll L = 1, R = 1e15, ans = 0;
	for (ll i = 1; i <= n; i++)
		a[i] = r(), L = max(L, a[i]);
	while (L <= R) {
		ll mid = (L + R) >> 1;
		if (check(mid))
			R = mid - 1, ans = mid;
		else
			L = mid + 1;
	}
	p(ans);
	return 0;
}
