//[GDCPC2023] A-Programming Contest
#include <cstdio>
using namespace std;
#define il inline
int t, y11, n, s[101], y2;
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
	t = read_int();
	for (int m = 1; m <= t; m++) {
		y11 = read_int(); n = read_int();
		for (int i = 1; i <= n; i++)
			s[i] = read_int();
		y2 = read_int();
		if (n == 0) {
			print_int(y2 - y11 + 1);
			putchar('\n');
			continue;
		}
		int sum = 0, cnt = 1;
		for (int i = y11; i <= y2; i++) {
			if (i == s[cnt])
				cnt++;
			else
				sum++;
		}
		print_int(sum);
		putchar('\n');
	}
	return 0;
}
