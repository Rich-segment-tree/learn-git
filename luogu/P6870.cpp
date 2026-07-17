//
//#define LOCAL
#include <bits/stdc++.h>
using namespace std;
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
#define Debug(x) cerr << #x << '=' << x << ' '
#define File(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
//#define int ll
//#define double ldb
const ll p = 1e9 + 7;
const int N = 360;
ll n;
ll c[N][N];
ll dp[N][N];
ll Qpow(ll a, ll b) {
	ll res = 1;
	while (b) {
		if (b & 1)
			res = res * a % p;
		a = a * a % p;
		b >>= 1;
	}
	return res;
}
void Init() {
	rep(i, 0, n) {
		c[i][0] = c[i][i] = 1;
		rep(j, 1, i - 1) {
			c[i][j] = (c[i - 1][j] + c[i - 1][j - 1]) % p;
		}
	}
}
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	cin >> n;
	Init();
	dp[1][1] = 1;
	rep(i, 2, n) {
		rep(j, 1, n) {
			if (j >= i)
				dp[i][j] = c[j][i] * Qpow(i - 1, j - i) % p;
			rep(k, 0, j) {
				if (i != k)
					dp[i][j] = (dp[i][j] + c[j][k] * dp[i - 1][j - k]) % p;
			}
		}
	}
	cout << dp[n][n];
	return 0;
}