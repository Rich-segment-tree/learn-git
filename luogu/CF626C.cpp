//Block Towers
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define il inline
il ll r() {ll s = 0, w = 1; char c = getchar(); while (c < '0' || c > '9') {if (c == '-')w = -1; c = getchar();} while (c >= '0' && c <= '9') {s = (s << 1) + (s << 3) + c - 48; c = getchar();} return s * w;}
il void p(ll x) {if (x < 0) {putchar('-'); x = -x;} if (x >= 10)p(x / 10); putchar(x % 10 + 48);}
const ll N = 200010;
ll n, m;
int main() {
	n = r(), m = r();
	for (ll i = 1;; i++)
		if (i / 2 >= n && i / 3 >= m && i / 2 + i / 3 - i / 6 >= n + m) {
			p(i);
			return 0;
		}
	return 0;
}
