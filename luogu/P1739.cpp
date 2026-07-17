//±Ì¥Ô Ω¿®∫≈∆•≈‰
#include <cstdio>
#include <stack>
using namespace std;
#define il inline
char a;
int i = 1, ok = 0;
il char read_char() {
	char ch = getchar();
	while (ch == ' ' || ch == '\n' || ch == '\t' || ch == '\r')ch = getchar();
	return ch;
}
int main() {
	while (1) {
		a = read_char();
		if (a == '(')
			ok++;
		else if (a == ')')
			ok--;
		if (ok < 0) {
			putchar('N');
			putchar('O');
			break;
		}
		if (a == '@') {
			if (ok == 0) {
				putchar('Y');
				putchar('E');
				putchar('S');
				break;
			}
			else {
				putchar('N');
				putchar('O');
				break;
			}
		}
	}
	return 0;
}
