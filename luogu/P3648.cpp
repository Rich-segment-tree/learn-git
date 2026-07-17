//[APIO2014] –Ú¡–∑÷∏Ó
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef long double ldb;
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
#define int ll
#define double ldb
const int N = 100010, M = 210;
int n, k, a[N], q[N], sum[N], pre[N][M];
int dp[N], g[N];
double slope(int i, int j) {
	if (sum[i] == sum[j]) return -1e18;
	return 1.0 * ((g[i] - sum[i] * sum[i]) - (g[j] - sum[j] * sum[j])) / (sum[j] - sum[i]);
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n >> k;
	for (int i = 1; i <= n; ++i) {
		cin >> a[i];
		sum[i] = sum[i - 1] + a[i];
	}
	for (int j = 1; j <= k; ++j) {
		int head = 1, tail = 0;
		q[++tail] = 0;
		for (int i = 1; i <= n; ++i) {
			while (head < tail && slope(q[head], q[head + 1]) <= sum[i])
				++head;
			dp[i] = g[q[head]] + sum[q[head]] * (sum[i] - sum[q[head]]);
			pre[i][j] = q[head];
			while (head < tail && slope(q[tail - 1], q[tail]) >= slope(q[tail], i))
				--tail;
			q[++tail] = i;
		}
		memcpy(g, dp, sizeof dp);
	}
	cout << dp[n] << '\n';
	for (int x = n, i = k; i >= 1; --i) {
		x = pre[x][i];
		cout << x << ' ';
	}
	return 0;
}
