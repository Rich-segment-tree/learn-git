//[NOIP2014 提高组] 生活大爆炸版石头剪刀布
#include <cstdio>
using namespace std;
#define il inline
const int N = 201;
int n, na, nb;
int a[N], b[N];
int wina, winb;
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
	n = read_int(), na = read_int(), nb = read_int();
	for (int i = 1, x; i <= na; i++) {
		x = read_int();
		int j = i;
		while (j <= n) {
			a[j] = x;
			j += na;
		}
	}
	for (int i = 1, x; i <= nb; i++) {
		x = read_int();
		int j = i;
		while (j <= n) {
			b[j] = x;
			j += nb;
		}
	}
	for (int i = 1; i <= n; i++) {
		if (a[i] == b[i])continue;
		else if (a[i] == 0 && b[i] == 1)winb++;
		else if (a[i] == 0 && b[i] == 2)wina++;
		else if (a[i] == 0 && b[i] == 3)wina++;
		else if (a[i] == 0 && b[i] == 4)winb++;
		else if (a[i] == 1 && b[i] == 0)wina++;
		else if (a[i] == 1 && b[i] == 2)winb++;
		else if (a[i] == 1 && b[i] == 3)wina++;
		else if (a[i] == 1 && b[i] == 4)winb++;
		else if (a[i] == 2 && b[i] == 0)winb++;
		else if (a[i] == 2 && b[i] == 1)wina++;
		else if (a[i] == 2 && b[i] == 3)winb++;
		else if (a[i] == 2 && b[i] == 4)wina++;
		else if (a[i] == 3 && b[i] == 0)winb++;
		else if (a[i] == 3 && b[i] == 1)winb++;
		else if (a[i] == 3 && b[i] == 2)wina++;
		else if (a[i] == 3 && b[i] == 4)wina++;
		else if (a[i] == 4 && b[i] == 0)wina++;
		else if (a[i] == 4 && b[i] == 1)wina++;
		else if (a[i] == 4 && b[i] == 2)winb++;
		else if (a[i] == 4 && b[i] == 3)winb++;
	}
	print_int(wina);
	putchar(' ');
	print_int(winb);
	return 0;
}
