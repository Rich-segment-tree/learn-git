// 简单的数学题
#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
int p, inv2, inv6;
inline ll ModAdd(ll x, ll y) { return (x += y) >= p ? x - p : x; }
inline ll ModSub(ll x, ll y) { return (x -= y) < 0 ? x + p : x; }
inline ll Mod(ll x) {
	if (x < p && x >= 0) return x;
	if (x < 0 && x >= -p) return x + p;
	x %= p; return x < 0 ? x + p : x;
}
inline ll Qpow(ll a, ll b) {
	ll res = 1;
	for (a %= p; b > 0; b >>= 1, a = a * a % p)
		if (b & 1) res = res * a % p;
	return res;
}
inline ll Inv(ll a) { return Qpow(a, p - 2); }
inline ll QMul(ll a, ll b) {
	ll res = 0;
	for (a %= p, b %= p; b > 0; b >>= 1, a = (a << 1) % p)
		if (b & 1) res = (res + a) % p;
	return res;
}
inline ll DengCha(ll n) {
	if (n <= 3e9) return n * (n + 1) % p * inv2 % p;
	return QMul(n, n + 1) * inv2 % p;
}
inline ll PingFangHe(ll n) {
	if (n <= 3e9) return n * (n + 1) % p * (2 * n + 1) % p * inv6 % p;
	return QMul(QMul(n, n + 1), 2 * n + 1) * inv6 % p;
}
inline ll LiFangHe(ll n) { auto tmp = DengCha(n); return tmp * tmp % p; }

const int MAXPRI = 1e7 + 1;
bool ispri[MAXPRI];
int pri[MAXPRI], cnt;
int phi[MAXPRI];
ll f[MAXPRI]; // f(n) = \phi(i) * i^2
ll pref[MAXPRI];
// (phi \times Id^2) * Id^2 = Id^3
void PreDo(int n = MAXPRI - 1) {
	memset(ispri, true, sizeof ispri);
	ispri[0] = ispri[1] = 0;
	phi[1] = 1;
	for (int i = 2; i <= n; ++i) {
		if (ispri[i]) {
			pri[++cnt] = i;
			phi[i] = i - 1;
		}
		for (int j = 1; j <= cnt && (ll)i * pri[j] <= n; ++j) {
			ispri[i * pri[j]] = 0;
			if (i % pri[j] == 0) {
				phi[i * pri[j]] = phi[i] * pri[j];
				break;
			}
			phi[i * pri[j]] = phi[i] * phi[pri[j]];
		}
	}
	for (int i = 1; i <= n; ++i) {
		f[i] = (ll)phi[i] * i % p * i % p;
		pref[i] = ModAdd(pref[i - 1], f[i]);
	}
}
std::unordered_map<ll, ll> sumf;
ll Pref(ll n) {
	if (n < MAXPRI) return pref[n];
	if (sumf.find(n) != sumf.end()) return sumf[n];
	ll res = LiFangHe(n);
	for (ll l = 2, r; l <= n; l = r + 1) {
		r = std::min(n, n / (n / l));
		auto tmp1 = ModSub(PingFangHe(r), PingFangHe(l - 1));
		res = ModSub(res, tmp1 * Pref(n / l) % p);
	}
	return sumf[n] = res;
}

ll n;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> p >> n;
	PreDo(); inv2 = Inv(2), inv6 = Inv(6);
	ll ans = 0;
	for (ll l = 1, r; l <= n; l = r + 1) {
		r = std::min(n, n / (n / l));
		auto tmp1 = DengCha(n / l); tmp1 = tmp1 * tmp1 % p;
		auto tmp2 = ModSub(Pref(r), Pref(l - 1));
		ans = ModAdd(ans, tmp2 * tmp1 % p);
	}
	cout << ans;
	return 0;
}
