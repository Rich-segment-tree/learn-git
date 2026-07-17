// [HAOI2011] Problem b
#include <bits/stdc++.h>
using ll = long long;
using std::cin;
using std::cout;
using std::min;

const int MAXN = 5e4 + 5;
int a, b, c, d, k;
bool isprime[MAXN];
int prime[MAXN], cnt;
int mu[MAXN], premu[MAXN];
void Prime() {
	cnt = 0;
	for (int i = 2; i <= 5e4; ++i) isprime[i] = 1;
	isprime[0] = isprime[1] = 0;
	mu[1] = 1;
	for (int i = 2; i <= 5e4; ++i) {
		if (isprime[i]) {
			prime[++cnt] = i;
			mu[i] = -1;
		}
		for (int j = 1; j <= cnt && i * prime[j] <= 5e4; ++j) {
			isprime[i * prime[j]] = 0;
			if (i % prime[j] == 0) {
				mu[i * prime[j]] = 0;
				break;
			}
			mu[i * prime[j]] = -mu[i];
		}
	}
	for (int i = 1; i <= 5e4; ++i)
		premu[i] = premu[i - 1] + mu[i];
}
ll calc(int n, int m) {
	ll res = 0;
	//	for (int d = 1; d <= min(n / k, m / k); ++d)
	//	res += 1ll * mu[d] * (m / k / d) * (n / k / d);
	n = n / k, m = m / k;
	for (int l = 1, r; l <= min(n, m); l = r + 1) {
		r = min({n, m, n / (n / l), m / (m / l)});
		res += 1ll * (n / l) * (m / l) * (premu[r] - premu[l - 1]);
	}
	return res;
}
void Solve() {
	cin >> a >> b >> c >> d >> k;
	ll ans = calc(b, d) - calc(a - 1, d) - calc(b, c - 1) + calc(a - 1, c - 1);
	cout << ans << '\n';
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	int t; cin >> t;
	Prime();
	while (t--) Solve();
	return 0;
}
