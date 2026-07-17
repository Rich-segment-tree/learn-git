//±¦Ïä
#include <cstdio>
using namespace std;
#define il inline
int a, b;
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
il int max(int a, int b) {if (a > b)return a; return b;}
il int min(int a, int b) {if (a > b)return b; return a;}
il int abs(int a) {if (a >= 0)return a; return -a;}
int main() {
	a = read_int(), b = read_int();
	print_int(min(abs(a), abs(b)) + abs(a - b));
	return 0;
}
