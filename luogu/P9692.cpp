//[GDCPC2023] C-Trading
#include <cstdio>
#include <algorithm>
using namespace std;
#define il inline
#define ull unsigned long long
ull t, n;
struct p {
	ull a, b;
} s[1000001];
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

il bool cmp(p s1, p s2) {
	return s1.a < s2.a;
}
int main() {
	t = read_ull();
	while (t) {
		ull sum = 0;
		n = read_ull();
		for (ull i = 1; i <= n; i++)
			s[i].a = read_ull(), s[i].b = read_ull();
		sort(s + 1, s + n + 1, cmp);
		ull l = 1, r = n;
		while (s[l].a < s[r].a && l < r) {
			int k = min(s[l].b, s[r].b);
			sum = sum + (k * (s[r].a - s[l].a));
			s[l].b -= k;
			s[r].b -= k;
			if (s[l].b == 0)
				l++;
			if (s[r].b == 0)
				r--;
		}
		print_ull(sum);
		putchar('\n');
		t--;
	}
	return 0;
}
