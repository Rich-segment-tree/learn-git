//[NOIP2015 提高组] 子串
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef string str;
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
#define int ll
//#define double ldb
char a[1010], b[1010];
int n, m, k1;
int dp[201][201] = {1}, sum[201][201];
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n >> m >> k1;
	cin >> a >> b;
	for (int i = 1; i <= n; ++i)
		for (int j = m; j >= 1; --j)
			for (int k = k1; k >= 1; --k)
				dp[j][k] = (dp[j][k] + (sum[j][k] = a[i - 1] == b[j - 1] ? sum[j - 1][k] + dp[j - 1][k - 1] : 0)) % 1000000007;
	cout << dp[m][k1];
	return 0;
}


