#include <bits/stdc++.h>
using std::cin; using std::cout;

const int MAXW = 610;
int w, h, n, dp[MAXW][MAXW];
void Min(int &x, int y) { if (x > y) x = y; }
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> w >> h >> n;
	for (int i = 1; i <= w; ++i) {
		for (int j = 1; j <= h; ++j) {
			dp[i][j] = i * j;
		}
	}
	for (int i = 1; i <= n; ++i) {
		int ww, hh; cin >> ww >> hh;
		dp[ww][hh] = 0;
	}
	for (int i = 1; i <= w; ++i) {
		for (int j = 1; j <= h; ++j) {
			for (int k = 1; k <= i; ++k) {
				Min(dp[i][j], dp[k][j] + dp[i - k][j]);
			}
			for (int k = 1; k <= j; ++k) {
				Min(dp[i][j], dp[i][k] + dp[i][j - k]);
			}
		}
	}
	cout << dp[w][h];
	return 0;
}
