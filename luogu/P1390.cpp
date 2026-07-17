//公约数的和
#include <bits/stdc++.h>
using ll = long long;
using std::cin;
using std::cout;

const int MAXN = 2e6 + 5;
int n;
bool isprime[MAXN];
int prime[MAXN], cnt;
int phi[MAXN];
ll prephi[MAXN];
void Init() {
	cnt = 0;
	for (int i = 2; i <= n; ++i) isprime[i] = 1;
	isprime[1] = 0;
	phi[1] = 1;
	for (int i = 2; i <= n; ++i) {
		if (isprime[i]) prime[++cnt] = i, phi[i] = i - 1;
		for (int j = 1; j <= cnt && i * prime[j] <= n; ++j) {
			isprime[i * prime[j]] = 0;
			if (i % prime[j] == 0) {
				phi[i * prime[j]] = prime[j] * phi[i];
				break;
			}
			phi[i * prime[j]] = phi[prime[j]] * phi[i];
		}
	}
	for (int i = 1; i <= n; ++i)
		prephi[i] = prephi[i - 1] + phi[i];
}
ll ans = 0;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	Init();
	//	for (int d = 1; d <= n; ++d) {
	//	ans += 1ll * phi[d] * (n / d) * (n / d);
	//	}
	for (int l = 1, r; l <= n; l = r + 1) {
		r = (n / l == 0 ? n : std::min(n / (n / l), n));
		ans += 1ll * (n / l) * (n / l) * (prephi[r] - prephi[l - 1]);
	}
	ans -= 1ll * n * (n + 1) / 2;
	ans /= 2;
	cout << ans;
	return 0;
}

