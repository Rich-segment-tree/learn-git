#include "headers/basic.h"
const int MAXN = 10;
int n, m;
ll a[MAXN][MAXN];
ll s[MAXN][MAXN];
void work() {
	rep(i, 1, n) rep(j, 1, m)
	s[i][j] = a[i][j] + s[i - 1][j] + s[i][j - 1] - s[i - 1][j - 1];
}
ll get(int x1, int y1, int x2, int y2) {
	return s[x2][y2] - s[x1 - 1][y2] - s[x2][y1 - 1] + s[x1 - 1][y1 - 1];
}