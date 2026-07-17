//[CSP-S 2023] ÃÜÂëËø
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define il inline
#define mem(a, b) memset(a, b, sizeof a)
#define debug(x) cerr << #x << '=' << x << ' '
#define FILE(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
const int N = 11;
int dp[N][N][N][N][N];
int n, a, b, c, d, e;
int ans;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin >> n;
	rep(i, 1, n) {
		cin >> a >> b >> c >> d >> e;
		rep(j, 1, 9) {
			++dp[(a + j) % 10][b][c][d][e];
			++dp[a][(b + j) % 10][c][d][e];
			++dp[a][b][(c + j) % 10][d][e];
			++dp[a][b][c][(d + j) % 10][e];
			++dp[a][b][c][d][(e + j) % 10];
			++dp[(a + j) % 10][(b + j) % 10][c][d][e];
			++dp[a][(b + j) % 10][(c + j) % 10][d][e];
			++dp[a][b][(c + j) % 10][(d + j) % 10][e];
			++dp[a][b][c][(d + j) % 10][(e + j) % 10];
		}
	}
	rep(a, 0, 9) rep(b, 0, 9) rep(c, 0, 9) rep(d, 0, 9) rep(e, 0, 9)
	ans += (dp[a][b][c][d][e] == n);
	cout << ans;
	return 0;
}
