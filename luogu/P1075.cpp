//[NOIP2012 普及组] 质因数分解
#include <cstdio>
using namespace std;
#define il inline
int n;
il int read_int() {
	int s = 0, w = 1; char ch = getchar();
	while (ch < '0' || ch > '9') {if (ch == '-')w = -1; ch = getchar();}
	while (ch >= '0' && ch <= '9') {s = (s << 1) + (s << 3) + ch - 48; ch = getchar();}
	return s * w;
}
il void print_int(int x) {
	if (x < 0) {putchar('-'); x = -x;}
	if (x >= 10)print_int(x / 10);
	putchar(x % 10 + 48);
}
int main() {
	n = read_int();
	for (int i = 2; i <= n; i++)
		if (n % i == 0) {
			print_int(n / i);
			return 0;
		}
	return 0;
}
