//¡¸QFOI R1¡¹ÌùÌù
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define il inline
char a;
il ll read_ll() {ll s = 0, w = 1; char c = getchar(); while (c < '0' || c > '9') {if (c == '-')w = -1; c = getchar();} while (c >= '0' && c <= '9') {s = (s << 1) + (s << 3) + c - 48; c = getchar();} return s * w;}
il void print_ll(ll x) {if (x < 0) {putchar('-'); x = -x;} if (x >= 10)print_ll(x / 10); putchar(x % 10 + 48);}
il void print_str(string x) {int l = x.length(), i = 0; for (; i < l; i++)putchar(x[i]);}
int main() {
	print_str("solution-");
	while (scanf("%c", &a) != EOF) {
		if ('A' <= a && a <= 'Z')
			putchar(a + 32);
		else if (a == '_')
			putchar('-');
		else
			putchar(a);
	}
	return 0;
}
