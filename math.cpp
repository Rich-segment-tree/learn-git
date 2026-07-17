#include "headers/basic.h"
const int N = 10;
int fac[N], ifac[N]; // 阶乘及其逆元
int inv[N]; // 逆元
ll cata[N]; // 卡特兰数
ll d[N]; // 错排
ll c[N][N]; // C_n^m
ll s[N][N]; // 第一类斯特林数
ll S[N][N]; // 第二类斯特林数
int A(int n, int m, int p) {
	return (ll)fac[n] * ifac[n - m] % p;
}
int C(int n, int m, int p) { // C_n^m
	if (n < 0 || m < 0 || n < m) return 0;
	return (ll)fac[n] * ifac[m] % p * ifac[n - m] % p;
}
int Lucas(int n, int m, int p) {
	if (m == 0) return 1;
	return C(n % p, m % p, p) * Lucas(n / p, m / p, p) % p;
}
void Work(int p) {
	fac[0] = 1;
	rep(i, 1, N - 1) fac[i] = (ll)fac[i - 1] * i % p;
	inv[1] = 1;
	rep(i, 2, N - 1) inv[i] = (p - p / i) * inv[p % i] % p;
	ifac[N - 1] = Qpow(fac[N - 1], p - 2, p);
	per(i, N - 2, 0) ifac[i] = (ll)ifac[i + 1] * (i + 1) % p;
	cata[0] = cata[1] = 1;
	rep(i, 2, N - 1) cata[i] = cata[i - 1] * (4 * i - 2) / (i + 1);
	d[1] = 0, d[2] = 1, d[3] = 2;
	rep(i, 4, N - 1) d[i] = (i - 1) * (d[i - 1] + d[i - 2]) % p;
	rep(i, 0, N - 1) {
		c[i][0] = c[i][i] = 1;
		rep(j, 1, i - 1)
		c[i][j] = (c[i - 1][j] + c[i - 1][j - 1]) % p;
	}
	s[0][0] = 1;
	rep(i, 1, N - 1) {
		s[i][0] = 0, s[i][i] = 1;
		rep(j, 1, i - 1)
		s[i][j] = (s[i - 1][j - 1] + (i - 1) * s[i - 1][j] % p) % p;
	}
}
bool ispri[N];
int pri[N], primecnt;
int factornum[N], g[N]; // 因数个数, 临时数组
ll Phi(ll n) {
	ll res = n;
	for (int i = 2; i * i <= n; i++) {
		if (n % i) continue;
		res = res / i * (i - 1);
		while (n % i == 0) n /= i;
	}
	if (n > 1) res = res / n * (n - 1); // 说明 n 是质数
	return res;
}
std::bitset<N> vis;
void Eratosthenes(int n) { // 埃氏筛 开了 O2
	vis.set();
	vis[0] = vis[1] = false;
	for (int i = 2; i * i <= n; ++i) {
		if (vis[i]) {
			for (int j = i * i; j <= n; j += i)
				vis[j] = false;
		}
	}
}
int phi[N]; // 欧拉函数φ
int mu[N]; // 莫比乌斯函数
void PrimePhiMu(int n) { // 线性筛素数，欧拉函数，莫比乌斯函数
	primecnt = 0;
	phi[1] = 1; mu[1] = 1;
	rep(i, 2, n) ispri[i] = 1;
	ispri[1] = false;
	rep(i, 2, n) {
		if (ispri[i]) {
			pri[++primecnt] = i;
			phi[i] = i - 1;
			mu[i] = -1;
		}
		for (int j = 1; j <= primecnt && i * pri[j] <= n; ++j) {
			ispri[i * pri[j]] = false;
			if (i % pri[j] == 0) {
				phi[i * pri[j]] = phi[i] * pri[j];
				mu[i * pri[j]] = 0;
				break;
			}
			phi[i * pri[j]] = phi[i] * phi[pri[j]];
			mu[i * pri[j]] = -mu[i];
		}
	}
}
void FactorNum(int n) {
	factornum[1] = 1;  // 1的因数个数为1
	g[1] = 0;		  // 1没有质因子，幂次为0
	for (int i = 2; i <= n; ++i) {
		if (ispri[i]) { // i是素数
			factornum[i] = 2;  // 质数有2个因数（1和自身）
			g[i] = 1;		  // 最小质因子是自身，幂次为1
		}
		else {
			// 复用素数表，通过线性筛的逻辑计算 g 和 factornum
			for (int j = 1; j <= primecnt && i * pri[j] <= n; ++j) {
				int p = pri[j];
				int x = i * p;
				if (i % p == 0) {
					g[x] = g[i] + 1;
					factornum[x] = factornum[i] / (g[i] + 1) * (g[i] + 2);
					break;
				}
				else {
					g[x] = 1;
					factornum[x] = factornum[i] * 2;
				}
			}
		}
	}
}
void Gaosixiaoyuan(int n, int m) {
	db a[n][m];
	for (int i = 1; i <= n; ++i) {
		int max_row = i;
		for (int j = i + 1; j <= n; ++j)
			if (fabs(a[j][i]) > fabs(a[max_row][i]))
				max_row = j;
		for (int j = 1; j <= m; ++j)
			swap(a[max_row][j], a[i][j]);
		if (Equal(a[i][i], 0.0)) { //如果为0, 直接无解
			// No Solution
			return;
		}
		for (int j = m; j >= 1; --j) //该行第i个系数化1
			a[i][j] /= a[i][i];
		for (int j = 1; j <= n; ++j) {
			if (j == i) continue;
			double tmp = a[j][i] / a[i][i];
			for (int k = 1; k <= m; ++k)
				a[j][k] -= a[i][k] * tmp;
		}
	}
}
void SequencePartitioning() { // 数列分块
	int k = 1e9 + 7;
	for (int l = 1, r = 0; l <= N - 1; l = r + 1) {
		r = (k / l == 0 ? N - 1 : min(k / (k / l), N - 1));
		//do other things
	}
}
ll Bsgs(ll a, ll b, ll p) { // a^x === b mod p
	map<ll, ll> hash; // 建立 hash 表
	hash.clear();
	b %= p;
	ll t = (int)sqrt(p) + 1;
	rep(i, 0, t - 1)
	hash[1ll * b * Qpow(a, i, p) % p] = i;
	a = Qpow(a, t, p);
	if (a == 0)
		return b == 0 ? 1 : -1;
	rep(i, 0, t) {
		ll val = Qpow(a, i, p);
		int j = hash.find(val) == hash.end() ? -1 : hash[val];
		if (j >= 0 && i * t - j >= 0)
			return i * t - j;
	}
	return -1;
}
