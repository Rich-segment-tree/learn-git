// YY的GCD
#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
const int MAXPRI = 1e7 + 10;
bool ispri[MAXPRI];
int pri[MAXPRI], cnt;
int mu[MAXPRI];
ll f[MAXPRI]; // f[t] = \sum_{k|t, k \in P} \mu(t/k)
ll pref[MAXPRI];
void PreDo(int n = MAXPRI - 5) {
	memset(ispri, 1, sizeof ispri);
	ispri[0] = ispri[1] = 0;
	mu[1] = 1;
	for (int i = 2; i <= n; ++i) {
		if (ispri[i]) {
			pri[++cnt] = i;
			mu[i] = -1;
		}
		for (int j = 1; j <= cnt && (ll)i * pri[j] <= n; ++j) {
			ispri[i * pri[j]] = 0;
			if (i % pri[j] == 0) {
				mu[i * pri[j]] = 0;
				break;
			}
			mu[i * pri[j]] = -mu[i];
		}
	}
	for (int i = 1; i <= cnt; ++i) {
		for (int j = pri[i]; j <= n; j += pri[i])
			f[j] += mu[j / pri[i]];
	}
	for (int i = 1; i <= n; ++i)
		pref[i] = pref[i - 1] + f[i];
}
int n, m;
void Solve() {
	cin >> n >> m;
	ll ans = 0;
	int up = std::min(n, m);
	for (int l = 1, r; l <= up; l = r + 1) {
		r = std::min({up, n / (n / l), m / (m / l)});
		ans += (ll)(n / l) * (m / l) * (pref[r] - pref[l - 1]);
	}
	cout << ans << '\n';
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	PreDo();
	int T; cin >> T;
	while (T--) Solve();
	return 0;
}
