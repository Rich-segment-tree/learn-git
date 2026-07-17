//×Ö·ûÈı½ÇĞÎ
#include <bits/stdc++.h>
using namespace std;
#define il inline
char a;
il char read_char() {char c = getchar(); while (c == ' ' || c == '\n' || c == '\t' || c == '\r')c = getchar(); return c;}
il void print_str(string x) {int l = x.length(), i = 0; for (; i < l; i++)putchar(x[i]);}
int main() {
	a = read_char();
	string b = "  ";
	b += a; b += '\n';
	b += ' '; b += a; b += a; b += a; b += '\n';
	b += a; b += a; b += a; b += a; b += a;
	print_str(b);
	return 0;
}
