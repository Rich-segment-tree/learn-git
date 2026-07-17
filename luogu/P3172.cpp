// [CQOI2015] 选数
#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
const int p = 1e9 + 7;
const int MAXPRI = 1e7 + 1;
bool ispri[MAXPRI];
int pri[MAXPRI], cnt, mu[MAXPRI], premu[MAXPRI];
void PreDo(int n = MAXPRI - 1) {
	for (int i = 2; i <= n; ++i) ispri[i] = 1;
	mu[1] = 1;
	for (int i = 2; i <= n; ++i) {
		if (ispri[i]) {
			pri[++cnt] = i;
			mu[i] = -1;
		}
		for (int j = 1; j <= cnt && 1ll * i * pri[j] <= n; ++j) {
			ispri[i * pri[j]] = 0;
			if (i % pri[j] == 0) {
				mu[i * pri[j]] = 0;
				break;
			}
			mu[i * pri[j]] = -mu[i];
		}
	}
	for (int i = 1; i <= n; ++i) premu[i] = premu[i - 1] + mu[i];
}

std::map<int, ll> summu;
ll PreMu(int n) {
	if (n < MAXPRI) return premu[n];
	if (summu.find(n) != summu.end()) return summu[n];
	ll res = 1;
	for (int l = 2, r; l <= n; l = r + 1) {
		r = std::min(n / (n / l), n);
		res -= 1ll * (r - l + 1) * PreMu(n / l);
	}
	return summu[n] = res;
}
int n, k, L, R;
ll Qpow(ll a, ll b) {
	ll res = 1;
	for (; b > 0; a = a * a % p, b >>= 1)
		if (b & 1) res = res * a % p;
	return res;
}
ll ans;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	PreDo();
	cin >> n >> k >> L >> R;
	L = ceil(1.0 * L / k), R = floor(1.0 * R / k);
	if (L > R) return cout << 0, 0;
	for (int l = 1, r; l <= R; l = r + 1) {
		r = std::min(R, R / (R / l));
		if ((L - 1) / l != 0)
			r = std::min(r, (L - 1) / ((L - 1) / l));
		ans += 1ll * (PreMu(r) - PreMu(l - 1)) * Qpow(R / l - (L - 1) / l, n) % p;
		ans %= p;
	}
	cout << (ans + p) % p;
	return 0;
}
