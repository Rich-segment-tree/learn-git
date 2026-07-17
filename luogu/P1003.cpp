//[NOIP2011 提高组] 铺地毯
#include <cstdio>
using namespace std;
#define il inline
const int N = 10000 + 5;
int a[N], b[N], x[N], y[N];
int n, x1, y11, ans = -1;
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
	for (int i = 1; i <= n; i++)
		a[i] = read_int(),
		       b[i] = read_int(),
		              x[i] = read_int(),
		                     y[i] = read_int();
	x1 = read_int(), y11 = read_int();
	for (int i = 1; i <= n; i++)
		if (x1 >= a[i] && y11 >= b[i] && x1 <= a[i] + x[i] && y11 <= b[i] + y[i])
			ans = i;
	print_int(ans);
	return 0;
}
