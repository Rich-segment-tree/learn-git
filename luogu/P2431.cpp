//正妹吃月饼
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define il inline
il ll r() {ll s = 0, w = 1; char c = getchar(); while (c < '0' || c > '9') {if (c == '-')w = -1; c = getchar();} while (c >= '0' && c <= '9') {s = (s << 1) + (s << 3) + c - 48; c = getchar();} return s * w;}
il void p(ll x) {if (x < 0) {putchar('-'); x = -x;} if (x >= 10)p(x / 10); putchar(x % 10 + 48);}
ll a, b, sum;
il ll weishu(ll x) {
	ll s = 0;
	for (; x; x -= (x & (-x)))
		s++;
	return s;
}
int main() {
	a = r(), b = r();
	for (ll i = a; i <= b; i++)
		sum = max(sum, weishu(i));
	p(sum);
	return 0;
}
