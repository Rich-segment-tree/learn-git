//[NOIP2007 普及组] 纪念品分组
#include <cstdio>
#include <algorithm>
using namespace std;
#define il inline
const int N = 30001;
int w, n, p[N];
int ans;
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
	w = read_int(); n = read_int();
	for (int i = 1; i <= n; i++)
		p[i] = read_int();
	sort(p + 1, p + n + 1);
	int l = 1, r = n;
	while (l <= r) {
		if (p[l] + p[r] <= w)
			l++, r--, ans++;
		else
			r--, ans++;
	}
	print_int(ans);
	return 0;
}
