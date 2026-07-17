#include<bits/stdc++.h>
using std::cin; using std::cout;

const int MAXN = 410;
int n, a[MAXN], s[MAXN];
bool dp[MAXN][MAXN];
int Get(int l, int r) { return s[r] - s[l - 1]; }
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	for (int i = 1; i <= n; ++i) {
		cin >> a[i];
		s[i] = s[i - 1] + a[i];
		dp[i][i] = 1;
	}
	for (int len = 1; len <= n; ++len) {
		for (int l = 1; l + len - 1 <= n; ++l) {
			int r = l + len - 1;
			for (int x = l; x < r && !dp[l][r]; ++x) {
				if (Get(l, x) == Get(x + 1, r) && dp[l][x] && dp[x + 1][r]) {
					dp[l][r] = 1;
					break;
				}
//				for (int y = x + 1; y < r; ++y) {
//					if (Get(l, x) == Get(y + 1, r) && dp[l][x] && dp[x + 1][y] && dp[y + 1][r]) {
//						dp[l][r] = 1;
//						break;
//					}
//				}
			}
			int x = l, y = r; // [l, x] [x + 1, y - 1] [y, r]
			while (x + 1 <= y - 1) {
				while (Get(l, x) > Get(y, r) && x + 1 <= y - 1) --y;
				if (Get(l, x) == Get(y, r) && dp[l][x] && dp[x + 1][y - 1] && dp[y][r]) {
					dp[l][r] = 1;
					break;
				}
				++x;
			}
		}
	}
	int ans = 0;
	for (int i = 1; i <= n; ++i) {
		for (int j = i; j <= n; ++j) {
			if (dp[i][j]) ans = std::max(ans, Get(i, j));
		}
	}
	cout << ans;
	return 0;
}
