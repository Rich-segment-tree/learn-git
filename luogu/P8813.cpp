//
#include <cstdio>
using namespace std;
#define ll long long
#define il inline
ll a1 = 1, a, b;
il int read_int() {int s = 0, w = 1; char c = getchar(); while (c < '0' || c > '9') {if (c == '-')w = -1; c = getchar();} while (c >= '0' && c <= '9') {s = (s << 1) + (s << 3) + c - 48; c = getchar();} return s * w;}
il void print_int(int x) {if (x < 0) {putchar('-'); x = -x;} if (x >= 10)print_int(x / 10); putchar(x % 10 + 48);}
int main() {
	a = read_int(), b = read_int();
	if (a == 1)
		print_int(1);
	else if (b == 1)
		print_int(a);
	else if (a > 31622 || b > 29)
		print_int(-1);
	else {
		for (int i = 1; i <= b; i++) {
			if (1e9 / a1 < a) {
				print_int(-1);
				return 0;
			}
			a1 *= a;
		}
		print_int(a1);
	}
	return 0;
}
