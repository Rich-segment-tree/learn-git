// 天守阁的地板
#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
const int p = 19260817;
ll Qpow(ll a, ll b) {
	ll res = 1;
	for (a %= p; b > 0; b >>= 1, a = a * a % p)
		if (b & 1) res = res * a % p;
	return res;
}
ll Inv(ll a) { return Qpow(a, p - 2); }

const int MAXN = 1e6 + 10;
bool ispri[MAXN];
int pri[MAXN], cnt, mu[MAXN];
int premu[MAXN];
ll fac[MAXN], invfac[MAXN];
void PreDo(int n = MAXN - 5) {
	fac[0] = 1;
	for (int i = 1; i <= n; ++i) fac[i] = fac[i - 1] * i % p;
	invfac[n] = Inv(fac[n]);
	for (int i = n - 1; i >= 0; --i) invfac[i] = invfac[i + 1] * (i + 1) % p;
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
	for (int i = 1; i <= n; ++i)
		premu[i] = premu[i - 1] + mu[i];
}
ll fcache[MAXN]; // f(n) = \sum_{i = 1}^t \mu(i) (n/i)^2
ll f(int n) {
	if (fcache[n]) return fcache[n];
	ll res = 0;
	for (int l = 1, r; l <= n; l = r + 1) {
		r = std::min(n, n / (n / l));
		res += (ll)(premu[r] - premu[l - 1]) * (n / l) * (n / l);
	}
	return fcache[n] = res;
}
int n;
void Solve() {
	cin >> n;
	ll fenmu = 1;
	for (int l = 1, r; l <= n; l = r + 1) {
		r = std::min(n, n / (n / l));
		fenmu = fenmu * Qpow(fac[r] * invfac[l - 1] % p, f(n / l)) % p;
	}
	cout << Qpow(fac[n], 2 * n) * Inv(fenmu * fenmu % p) % p << '\n';
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	PreDo();
	int T; cin >> T;
	while (T--) Solve();
	return 0;
}
