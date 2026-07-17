//[MtOI2019] 永夜的报应
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define il inline
il ll r() {ll s = 0, w = 1; char c = getchar(); while (c < '0' || c > '9') {if (c == '-')w = -1; c = getchar();} while (c >= '0' && c <= '9') {s = (s << 1) + (s << 3) + c - 48; c = getchar();} return s * w;}
il void p(ll x) {if (x < 0) {putchar('-'); x = -x;} if (x >= 10)p(x / 10); putchar(x % 10 + 48);}
ll n, a;
int main() {
	n = r();
	a = r();
	for (ll i = 2; i <= n; i++) {
		ll b = r();
		a ^= b;
	}
	p(a);
	return 0;
}
