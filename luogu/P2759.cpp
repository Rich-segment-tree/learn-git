//奇怪的函数
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define il inline
il ll r() {ll s = 0, w = 1; char c = getchar(); while (c < '0' || c > '9') {if (c == '-')w = -1; c = getchar();} while (c >= '0' && c <= '9') {s = (s << 1) + (s << 3) + c - 48; c = getchar();} return s * w;}
il void p(ll x) {if (x < 0) {putchar('-'); x = -x;} if (x >= 10)p(x / 10); putchar(x % 10 + 48);}
ll n;
ll L = 1, R = 3e10;
int main() {
	n = r();
	while (L < R) {
		ll mid = (L + R) >> 1;
		ll len = (ll)(mid * log10(mid * 1.0)) + 1;
		if (len < n)L = mid + 1;
		else R = mid;
	}
	p(L);
	return 0;
}
