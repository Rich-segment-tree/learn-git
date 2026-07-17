//[NOIP2010 �����] �ڹ���
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
#define int ll
//ifstream is(".in",ios::in);
//ofstream os(".out",ios::out);
//#define cin is
//#define cout os
const int N = 351, M = 41;
int n, m;
int a[N], cnt[M];
int dp[M][M][M][M];
int max(int a, int b, int c, int d) {
	return max(max(a, b), max(c, d));
}
int dfs(int pos, int cnt1, int cnt2, int cnt3, int cnt4) {
	if (pos == n) return a[n];
	if (dp[cnt1][cnt2][cnt3][cnt4] != -1)
		return dp[cnt1][cnt2][cnt3][cnt4];
	int res = 0;
	res = max(cnt1 ? dfs(pos + 1, cnt1 - 1, cnt2, cnt3, cnt4) : 0ll,
	          cnt2 ? dfs(pos + 2, cnt1, cnt2 - 1, cnt3, cnt4) : 0ll,
	          cnt3 ? dfs(pos + 3, cnt1, cnt2, cnt3 - 1, cnt4) : 0ll,
	          cnt4 ? dfs(pos + 4, cnt1, cnt2, cnt3, cnt4 - 1) : 0ll
	         );
	return dp[cnt1][cnt2][cnt3][cnt4] = res + a[pos];
}
signed main() {
	//	ios::sync_with_stdio(0);
	//	cin.tie(0), cout.tie(0);
	cin >> n >> m;
	for (int i = 1; i <= n; ++i)
		cin >> a[i];
	for (int i = 1, x; i <= m; ++i) {
		cin >> x;
		++cnt[x];
	}
	mem(dp, -1);
	cout << dfs(1, cnt[1], cnt[2], cnt[3], cnt[4]);
	return 0;
}
/*
9 5
6 10 14 2 8 8 18 5 17
1 3 1 2 1

*/
