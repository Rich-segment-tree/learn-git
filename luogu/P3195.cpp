//[HNOI2008] ���װ��
#pragma GCC optimize("Ofast")
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef long double ldb;
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
#define int ll
#define double ldb
const int N = 50010;
int n, l;
int sum[N], dp[N];
int que[N], head = 1, tail = 0;
//dp[i]��ʾ��i��β����Ѵ�
//++L��
//S[n] = ��C[i] + 1, dp[i] = min(dp[j] + (S[i] - S[j] - L) ^ 2)��++L
//dp[i] = dp[j] + S[i] ^ 2 - 2S[i] * (S[j] + L) + (S[j] + L) ^ 2
//dp[i] - S[i] ^ 2 = dp[j] - 2S[i] * (S[j] + L) + (S[j] + L) ^ 2
//(2 * S[i]) * S[j] + (dp[i] - S[i] ^ 2 + 2S[i]L) = (dp[j] + (S[j] + L) ^ 2)
//	k	  *  x   +			 b			   =		   y
int X(int j) {
	return sum[j];
}
int Y(int j) {
	return dp[j] + (sum[j] + l) * (sum[j] + l);
}
double slope(int i, int j) {
	return (double)((Y(j) - Y(i)) / (X(j) - X(i)));
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n >> l;
	++l;
	for (int i = 1; i <= n; ++i) {
		cin >> sum[i];
		sum[i] += sum[i - 1] + 1;
	}
	que[++tail] = 0;
	for (int i = 1; i <= n; ++i) {
		while (head < tail && slope(que[head], que[head + 1]) <= 2 * sum[i])
			++head;
		int j = que[head];
		dp[i] = dp[j] + (sum[i] - sum[j] - l) * (sum[i] - sum[j] - l);
		while (head < tail && slope(que[tail - 1], que[tail]) >= slope(que[tail - 1], i))
			--tail;
		que[++tail] = i;
	}
	cout << dp[n];
	return 0;
}
