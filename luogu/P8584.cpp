//探索未知
#include <cstdio>
using namespace std;
#define ll long long
#define il inline
const ll N = 1010;
ll n, a, b, opt;
ll fson, fmo;
il ll read_ll() {ll s = 0, w = 1; char c = getchar(); while (c < '0' || c > '9') {if (c == '-')w = -1; c = getchar();} while (c >= '0' && c <= '9') {s = (s << 1) + (s << 3) + c - 48; c = getchar();} return s * w;}
il void print_ll(ll x) {if (x < 0) {putchar('-'); x = -x;} if (x >= 10)print_ll(x / 10); putchar(x % 10 + 48);}
il void swap(ll &x, ll &y) {ll t = x; x = y; y = t;}
il ll gcd(ll x, ll y) {
	ll r = x % y;
	while (r)
		x = y, y = r, r = x % y;
	return y;
}
int main() {
	//	freopen("explore.in","r",stdin);
	//	freopen("explore.out","w",stdout);
	n = read_ll();
	fson = 0, fmo = 1;
	for (int i = 1; i <= n; i++) {
		a = read_ll(), b = read_ll(), opt = read_ll();
		if (a == 0)continue;
		if (opt == 1) {
			ll gcddd = gcd(a, b);
			a /= gcddd, b /= gcddd, fson = fson * b + fmo * a, fmo *= b;
			ll gcdd = gcd(fson, fmo);
			fson /= gcdd, fmo /= gcdd;
		}
		else if (opt == 2) {
			ll gcddd = gcd(a, b);
			a /= gcddd, b /= gcddd, fson = fson * b - fmo * a, fmo *= b;
			ll gcdd = gcd(fson, fmo);
			fson /= gcdd, fmo /= gcdd;
		}
	}
	if (fmo < 0)
		fmo = -fmo, fson = -fson;
	if (fson % fmo == 0)
		print_ll(fson / fmo);
	else
		print_ll(fson), putchar('/'), print_ll(fmo);
	return 0;
}
