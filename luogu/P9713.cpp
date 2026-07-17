//¡¸QFOI R1¡¹±§±§
#include <bits/stdc++.h>
using namespace std;
#define il inline
#define ll long long
ll a, b, c, a1, b1, c1, m, op, k, v;
ll memory[4];
il ll read_ll() {ll s = 0; char c = getchar(); while (c < '0' || c > '9')c = getchar(); while (c >= '0' && c <= '9') {s = (s << 1) + (s << 3) + c - 48; c = getchar();} return s;}
il void print_ll(ll x) {if (x >= 10)print_ll(x / 10); putchar(x % 10 + 48);}
int main() {
	a1 = a = read_ll(), b1 = b = read_ll(), c1 = c = read_ll(), m = read_ll();
	v = a1 * b1 * c1;
	for (ll i = 1; i <= m; i++) {
		op = read_ll(), k = read_ll();
		if (op == 1 && k > memory[1]) {
			a = max(0ll, a1 - k);
			memory[1] = k;
		}
		if (op == 2 && k > memory[2]) {
			b = max(0ll, b1 - k);
			memory[2] = k;
		}
		if (op == 3 && k > memory[3]) {
			c = max(0ll, c1 - k);
			memory[3] = k;
		}
		v = a * b * c;
		print_ll(v), putchar('\n');
	}
	return 0;
}
