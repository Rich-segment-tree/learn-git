//������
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
const int MAXN = 16;
const db INF = 1e18;
int n;
struct cheese {
	db x, y;
} c[MAXN];
db dis(int i, int j) {
	db x = c[i].x - c[j].x;
	db y = c[i].y - c[j].y;
	return sqrt(x * x + y * y);
}
db dp[1 << MAXN][MAXN];
inline ll Bin(int x) { return 1ll << x; }
template<typename Tp> inline Tp SetBit(Tp x, int i) { return x | (Bin(i)); }
template<typename Tp> inline int GetBit(Tp x, int i) { return (x >> i) & 1; }
db ans = INF;
int main() {
	ios::sync_with_stdio(false), cin.tie(nullptr);
	cin >> n;
	rep(i, 1, n) cin >> c[i].x >> c[i].y;
	c[0].x = c[0].y = 0;
	Mem(dp, 0x7f);
	rep(i, 1, n)
	dp[Bin(i - 1)][i] = dis(i, 0);
	rep(i, 0, (1 << n) - 1) {
		rep(j, 1, n) {
			if (!GetBit(i, j - 1)) continue;
			rep(k, 1, n) {
				if (j == k || !GetBit(i, k - 1)) continue;
				dp[i][k] = std::min(dp[i][k], dp[i - Bin(k - 1)][j] + dis(j, k));
			}
		}
	}
	rep(i, 1, n) ans = std::min(ans, dp[(1 << n) - 1][i]);
	cout << std::fixed << std::setprecision(2) << ans;
	return 0;
}