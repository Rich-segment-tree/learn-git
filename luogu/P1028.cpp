//[NOIP2001 普及组] 数的计算
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
const int N = 1010;
int n, dp[N];
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n;
	for (int i = 1; i <= n; ++i) {
		for (int j = 1; (j << 1) <= i; ++j)
			dp[i] += dp[j];
		++dp[i];
	}
	cout << dp[n];
	return 0;
}
