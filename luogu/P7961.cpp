//
#include <bits/stdc++.h>
using std::cin;
using std::cout;
using std::ios;
using ll = long long;
using ull = unsigned long long;
using uint = unsigned int;
using db = double;
using ldb = long double;
using str = std::string;
using pii = std::pair<int, int>;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define mp make_pair
#define popb pop_back
#define popf pop_front
#define pushb push_back
#define pushf push_front
#define ft first
#define sd second
#define Mem(a, b) memset(a, b, sizeof a)
#define Copy(a, b) memcpy(a, b, sizeof b)
#define Debug(x) cerr << #x << '=' << x << ' '
#define File(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
// #define int ll
// #define double ldb
const ll mod = 998244353, MAXM = 110, MAXN = 40;
ll v[MAXM];
ll dp[MAXM][MAXN][MAXN][MAXM];
ll c[MAXN][MAXN];
int n, m, K;
int CountBit(int x) {
	int res = 0;
	for (; x; ++res) x &= (x - 1);
	return res;
}
ll Qpow(ll a, ll b, ll p = mod) {
	ll res = 1;
	for (; b; a = a * a % p, b >>= 1)
		if (b & 1) res = res * a % p;
	return res;
}
void Work() {
	c[0][0] = c[1][0] = c[1][1] = 1;
	rep(i, 2, n) {
		c[i][0] = 1;
		rep(j, 1, i)
		c[i][j] = (c[i - 1][j] + c[i - 1][j - 1]) % mod;
	}
}
ll Dfs(int pos, int suma, int sum1, int p) {
	if (pos == m + 1)
		return suma >= n && sum1 + CountBit(p) <= K;
	if (dp[pos][suma][sum1][p] != -1) return dp[pos][suma][sum1][p];
	ll res = 0;
	rep(i, 0, n - suma) {
		ll ret = Dfs(pos + 1, suma + i, sum1 + ((p + i) % 2), (p + i) / 2) * c[n - suma][i] % mod * Qpow(v[pos], i) % mod;
		res = (res + ret) % mod;
	}
	return dp[pos][suma][sum1][p] = res;
}
int main() {
	ios::sync_with_stdio(false), cin.tie(nullptr);
	cin >> n >> m >> K;
	Work();
	rep(i, 0, m) cin >> v[i];
	Mem(dp, -1);
	cout << Dfs(0, 0, 0, 0);
	return 0;
}