//·½¸ñ
#include <cstdio>
using namespace std;
#define ull unsigned long long
#define il inline
ull n, m;
ull tong[10], a[2001][2001];
ull ans, sum;
il ull read_ull() {
	ull s = 0, w = 1; char ch = getchar();
	while (ch < '0' || ch > '9') {if (ch == '-')w = -1; ch = getchar();}
	while (ch >= '0' && ch <= '9') {s = (s << 1) + (s << 3) + ch - 48; ch = getchar();}
	return s * w;
}
il void print_ull(ull x) {
	if (x < 0) {putchar('-'); x = -x;}
	if (x >= 10)print_ull(x / 10);
	putchar(x % 10 + 48);
}
int main() {
	n = read_ull(), m = read_ull();
	for (ull i = 1; i <= n; i++)
		for (ull j = 1; j <= m; j++)
			a[i][j] = read_ull(), tong[a[i][j]]++;
	for (ull i = 1; i <= n; i++) {
		for (ull j = 1; j <= m; j++) {
			if (a[i - 1][j] == a[i][j])sum++;
			if (a[i][j - 1] == a[i][j])sum++;
			if (a[i][j + 1] == a[i][j])sum++;
			if (a[i - 1][j] == a[i][j])sum++;
			ans += (tong[a[i][j]] - sum - 1);
			sum = 0;
		}
	}
	print_ull(ans);
	return 0;
}
