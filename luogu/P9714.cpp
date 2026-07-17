//¡¸QFOI R1¡¹ÃşÃş
#include <bits/stdc++.h>
using namespace std;
#define il inline
const int N = 2010;
int T, n, a[N], b[N], t[N];
il int read_int() {int s = 0, w = 1; char c = getchar(); while (c < '0' || c > '9') {if (c == '-')w = -1; c = getchar();} while (c >= '0' && c <= '9') {s = (s << 1) + (s << 3) + c - 48; c = getchar();} return s * w;}
il void print_str(string x) {int l = x.length(), i = 0; for (; i < l; i++)putchar(x[i]);}
il bool equal() {
	for (int i = 1; i <= n; i++)
		if (a[i] != b[i])
			return 0;
	return 1;
}
il bool can() {
	for (int i = 0; i <= 1000; i++) {
		for (int j = 0; j <= i; j++) {
			for (int k = 1; k <= n; k++)
				a[k] = t[k] * i + t[n - k + 1] * j;
			if (equal())
				return 1;
		}
	}
	return 0;
}
int main() {
	T = read_int();
	while (T--) {
		n = read_int();
		for (int i = 1; i <= n; i++)
			t[i] = read_int();
		for (int i = 1; i <= n; i++)
			b[i] = read_int();
		if (can())
			print_str("Yes"), putchar('\n');
		else
			print_str("No"), putchar('\n');
	}
	return 0;
}
