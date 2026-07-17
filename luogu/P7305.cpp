//[COCI2018-2019#1] Cipele
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define il inline
il ll re() {ll s = 0, w = 1; char c = getchar(); while (c < '0' || c > '9') {if (c == '-')w = -1; c = getchar();} while (c >= '0' && c <= '9') {s = (s << 1) + (s << 3) + c - 48; c = getchar();} return s * w;}
il void p(ll x) {if (x < 0) {putchar('-'); x = -x;} if (x >= 10)p(x / 10); putchar(x % 10 + 48);}
const ll N = 100010;
ll n, m, L[N], R[N];
ll should, l, r;
il bool check(ll x) {
	ll t = 1, w = 1, s = 0;
	while (t <= n && w <= m) //双指针
		if (abs(L[t] - R[w]) <= x)
			t++, w++, s++;
		else if (should == n)w++;
		else t++;
	return s == should;
}
int main() {
	n = re(), m = re();
	for (ll i = 1; i <= n; i++)
		L[i] = re();
	for (ll i = 1; i <= m; i++)
		R[i] = re();
	should = min(n, m);
	sort(L + 1, L + n + 1);
	sort(R + 1, R + m + 1);
	l = 0, r = 1e9;
	while (l < r) {
		ll mid = (l + r) >> 1;
		if (check(mid))r = mid;
		else l = mid + 1;
	}
	p(r);
	return 0;
}
