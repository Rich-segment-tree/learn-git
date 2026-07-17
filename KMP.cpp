#include "headers/basic.h"
const int N = 10;
int n, m; // n = lens1, m = lens2
int nxt[N], f[N];
int res; // s1在s2中出现的次数
char s1[N], s2[N];
void Kmp() {
	nxt[1] = 0;
	for (int i = 2, j = 0; i <= m; ++i) {
		while (j > 0 && s1[i] != s1[j + 1])
			j = nxt[j];
		if (s1[i] == s1[j + 1]) ++j;
		nxt[i] = j;
	}
	for (int i = 1, j = 0; i <= n; ++i) {
		while (j > 0 && (j == m || s2[i] != s1[j + 1]))
			j = nxt[j];
		if (s2[i] == s1[j + 1]) ++j;
		f[i] = j;
		if (f[i] == m) ++res;
	}
}
