//【模板】杜教筛
#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
const int MAXPRI = (1 << 24) + 1;
bool ispri[MAXPRI];
int pri[MAXPRI], cnt;
int mu[MAXPRI], phi[MAXPRI];
ll premu[MAXPRI], prephi[MAXPRI];
void PreDo(int n = MAXPRI - 1) {
	for (int i = 2; i <= n; ++i) ispri[i] = true;
	mu[1] = 1, phi[1] = 1;
	for (int i = 2; i <= n; ++i) {
		if (ispri[i]) {
			pri[++cnt] = i;
			mu[i] = -1;
			phi[i] = i - 1;
		}
		for (int j = 1; j <= cnt && 1ll * i * pri[j] <= n; ++j) {
			ispri[i * pri[j]] = false;
			if (i % pri[j] == 0) {
				mu[i * pri[j]] = 0;
				phi[i * pri[j]] = phi[i] * pri[j];
				break;
			}
			mu[i * pri[j]] = -mu[i];
			phi[i * pri[j]] = phi[i] * phi[pri[j]];
		}
	}
	for (int i = 1; i <= n; ++i)
		premu[i] = premu[i - 1] + mu[i],
		           prephi[i] = prephi[i - 1] + phi[i];
}

std::unordered_map<int, ll> summu, sumphi;
ll PrePhi(int n) {
	if (n < MAXPRI) return prephi[n];
	if (sumphi.find(n) != sumphi.end()) return sumphi[n];
	ll res = 1ll * n * (n + 1ll) / 2; // 防溢出
	for (ll l = 2, r; l <= n; l = r + 1) {
		r = std::min(n / (n / l), (ll)n);
		res -= 1ll * (r - l + 1) * PrePhi(n / l);
	}
	return sumphi[n] = res; // 记忆化
}
ll PreMu(int n) {
	if (n < MAXPRI) return premu[n];
	if (summu.find(n) != summu.end()) return summu[n];
	ll res = 1ll;
	for (ll l = 2, r; l <= n; l = r + 1) {
		r = std::min(n / (n / l), (ll)n);
		res -= 1ll * (r - l + 1) * PreMu(n / l);
	}
	return summu[n] = res;
}

ll n;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	PreDo();
	int T; cin >> T;
	while (T--) {
		cin >> n;
		cout << PrePhi(n) << ' ' << PreMu(n) << '\n';
	}
	return 0;
}
