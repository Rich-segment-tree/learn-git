#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;

const int MAXN = 450005, p = 1000003;
int Qpow(int a, int b) {
	int res = 1;
	for (; b; a = (ll)a * a % p, b >>= 1)
		if (b & 1) res = (ll)res * a % p;
	return res;
}
const int MAXFAC = MAXN * 2;
int fac[MAXFAC], ifac[MAXFAC];
void Init() {
	fac[0] = 1;
	for (int i = 1; i < MAXFAC; ++i) fac[i] = (ll)fac[i - 1] * i % p;
	ifac[MAXFAC - 1] = Qpow(fac[MAXFAC - 1], p - 2);
	for (int i = MAXFAC - 2; i >= 0; --i) ifac[i] = (ll)ifac[i + 1] * (i + 1) % p;
}
int C(int n, int m) {
	if (n < 0 || m < 0 || n < m) return 0;
	return (ll)fac[n] * ifac[m] % p * ifac[n - m] % p;
}
char s[MAXN];
int c[27], k, n;
int dp[27][105];
int ans;
void Solve() {
	memset(s, 0, sizeof s); cin >> (s + 1); n = strlen(s + 1);
	memset(c, 0, sizeof c), k = 0;
	for (int i = 1; i <= n; ++i) {
		++c[s[i]- 'a' + 1];
		if (s[i] != s[i - 1]) ++k;
	}
	memset(dp, 0, sizeof dp);
	int sum = 0;
	dp[0][0] = 1;
	
	for (int i = 0; i < 26; ++i) {
		sum += c[i];
		if (c[i + 1] == 0) {
			for (int j = 0; j <= k; ++j) dp[i + 1][j] = dp[i][j];
			continue;
		}
		for (int j = 0; j <= std::min(sum, k); ++j) {
			if (!dp[i][j]) continue;
			// cout << i << ' ' << j << ' ' << dp[i][j] << '\n';
			for (int l1 = 0; l1 <= std::min(j + 1, k); ++l1) {
				for (int l2 = 0; l2 <= std::min(sum - j, k); ++l2) {
					if (j + l1 + 2 * l2 > k) continue;
					if (l1 + l2 == 0 || l1 + l2 > c[i + 1]) continue;
					dp[i + 1][j + l1 + 2 * l2] += 
					(ll)dp[i][j] * C(j + 1, l1) % p * C(sum - j, l2) % p * C(c[i + 1] - 1, l1 + l2 - 1) % p;
					dp[i + 1][j + l1 + 2 * l2] %= p;
				}
			}
		}
	}
	ans = dp[26][k];
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	int t; cin >> t;
	Init();
	for (int ca = 1; ca <= t; ++ca) {
		Solve();
		cout << "Case #" << ca << ": " << ans << "\n";
	}
	return 0;
}
