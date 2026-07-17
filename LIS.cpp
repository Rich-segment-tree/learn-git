#include "headers/basic.h"
const int N = 10;
int n;
int a[N], dp[N], ans;
void Lis1() {
	rep(i, 1, n) {
		dp[i] = 1;
		rep(j, 1, i - 1) {
			if (a[j] < a[i])
				dp[i] = max(dp[i], dp[j] + 1);
		}
		ans = max(ans, dp[i]);
	}
}
void Lis2() {
	rep(i, 0, n) dp[i] = INF;
	dp[0] = -INF; // dp[k] 表示长度为 k 的上升子序列的最小末尾元素。
	rep(i, 1, n) {
		int pos = lower_bound(dp + 1, dp + ans + 1, a[i]) - dp;
		if (pos == ans + 1) dp[++ans] = a[i];
		else dp[pos] = a[i];
	}
}

