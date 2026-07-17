//[NOIP2003 ÆÕ¼°×é] Æ¹ÅÒÇò
#include <cstdio>
using namespace std;
#define il inline
char str[70000];
int cnt;
il char read_char() {
	char ch = getchar();
	while (ch == ' ' || ch == '\n' || ch == '\t' || ch == '\r')ch = getchar();
	return ch;
}
il void print_int(int x) {
	if (x < 0) {putchar('-'); x = -x;}
	if (x >= 10)print_int(x / 10);
	putchar(x % 10 + 48);
}
il void ping_pong(int n) {
	int a = 0, b = 0;
	for (int i = 1; i <= cnt; i++) {
		if (str[i] == 'W')
			a++;
		if (str[i] == 'L')
			b++;
		if ((a >= n || b >= n) && (a - b >= 2 || b - a >= 2)) {
			print_int(a);
			putchar(':');
			print_int(b);
			putchar('\n');
			a = b = 0;
		}
	}
	print_int(a);
	putchar(':');
	print_int(b);
	putchar('\n');
	a = b = 0;
}
int main() {
	char x = read_char();
	while (x != 'E') {
		str[++cnt] = x;
		x = read_char();
	}
	ping_pong(11);
	putchar('\n');
	ping_pong(21);
	return 0;
}
