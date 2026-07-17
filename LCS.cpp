#include "headers/basic.h"
const int N = 10;
int n, m;
int dp[N][N], a[N], b[N];
int f[N], mapp[N], ans;
void Lcs1() {
	rep(i, 1, n)
	rep(j, 1, m)
	if (a[i] == b[j])
		dp[i][j] = dp[i - 1][j - 1] + 1;
	else
		dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
	ans = dp[n][m];
}
void Lcs2() {
	rep(i, 1, n) mapp[a[i]] = i;
	Mem(f, 0x3f); // f[k]表示长度为 k 的 LIS 的最小末尾元素（便于后续延长序列）。
	rep(i, 1, m) {
		int val = mapp[b[i]];
		int pos = lower_bound(f + 1, f + ans + 1, val) - f;
		if (pos == ans + 1) f[++ans] = val;
		else f[pos] = val;
	}
}
