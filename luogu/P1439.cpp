//【模板】最长公共子序列
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define il inline
il ll r() {ll s = 0, w = 1; char c = getchar(); while (c < '0' || c > '9') {if (c == '-')w = -1; c = getchar();} while (c >= '0' && c <= '9') {s = (s << 1) + (s << 3) + c - 48; c = getchar();} return s * w;}
il void p(ll x) {if (x < 0) {putchar('-'); x = -x;} if (x >= 10)p(x / 10); putchar(x % 10 + 48);}
const ll N = 100010;
ll n, a[N], L[N];
map<int, int> mp;
int main() {
	n = r();
	for (ll i = 1; i <= n; i++) {
		ll x = r();
		mp[x] = i;
	}
	for (ll i = 1; i <= n; i++) {
		ll x = r();
		a[i] = mp[x];
	}
	L[1] = a[1];
	ll len = 1;
	for (ll i = 2; i <= n; i++) {
		ll l = 0, r = len, mid;
		if (a[i] > L[len])
			L[++len] = a[i];
		else {
			while (l < r) {
				mid = (l + r) / 2;
				if (L[mid] > a[i])r = mid;
				else l = mid + 1;
			}
			L[l] = min(a[i], L[l]);
		}
	}
	p(len);
	return 0;
}
