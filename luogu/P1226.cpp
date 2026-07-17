//¡¾Ä£°å¡¿¿ìËÙÃİ
#include <cstdio>
using namespace std;
#define ll long long
#define il inline
ll a, b, p;
il ll read_ll() {
	ll s = 0, w = 1; char ch = getchar();
	while (ch < '0' || ch > '9') {if (ch == '-')w = -1; ch = getchar();}
	while (ch >= '0' && ch <= '9') {s = (s << 1) + (s << 3) + ch - 48; ch = getchar();}
	return s * w;
}
il void print_ll(ll x) {
	if (x < 0) {putchar('-'); x = -x;}
	if (x >= 10)print_ll(x / 10);
	putchar(x % 10 + 48);
}
il ll quickpow() {
	ll z = b, d = a, sum = 1;
	while (z > 0) {
		if (z & 1) {
			sum *= d;
			sum %= p;
		}
		d *= d;
		d %= p;
		z >>= 1;
	}
	return sum;
}
int main() {
	a = read_ll(); b = read_ll(); p = read_ll();
	ll ans = quickpow();
	print_ll(a);
	putchar('^');
	print_ll(b);
	putchar(' ');
	putchar('m');
	putchar('o');
	putchar('d');
	putchar(' ');
	print_ll(p);
	putchar('=');
	print_ll(ans);
	return 0;
}
