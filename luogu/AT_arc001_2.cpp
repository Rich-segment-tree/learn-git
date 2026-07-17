//[ARC001B] リモコン
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define il inline
il ll read_ll() {ll s = 0, w = 1; char c = getchar(); while (c < '0' || c > '9') {if (c == '-')w = -1; c = getchar();} while (c >= '0' && c <= '9') {s = (s << 1) + (s << 3) + c - 48; c = getchar();} return s * w;}
il void print_ll(ll x) {if (x < 0) {putchar('-'); x = -x;} if (x >= 10)print_ll(x / 10); putchar(x % 10 + 48);}
ll a, b, times[11] = {0, 1, 2, 3, 2, 1, 2, 3, 3, 2, 1};
int main() {
	a = read_ll(), b = read_ll();
	ll c = abs(a - b);
	print_ll(times[c % 10] + c / 10);
	putchar('\n');
	return 0;
}
