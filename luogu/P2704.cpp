//[NOI2001] �ڱ����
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
const int MAXN = 101, MAXM = 11;
int n, m;
int moun[MAXN];
int dp[MAXN][610][610];
int cnt1[610];
int st[610], cnt;
inline ll Bin(int x) { return 1ll << x; }
template<typename Tp> inline Tp SetBit(Tp x, int i) { return x | (Bin(i)); }
template<typename Tp> inline Tp ClearBit(Tp x, int i) { return x & (~Bin(i)); }
template<typename Tp> inline Tp FlipBit(Tp x, int i) { return x ^ Bin(i); }
template<typename Tp> inline int GetBit(Tp x, int i) { return (x >> i) & 1; }
template<typename Tp> inline int CountBit(Tp x) {
	int res = 0;
	for (; x; ++res) x &= (x - 1);
	return res;
}
int ans;
int main() {
	ios::sync_with_stdio(false), cin.tie(nullptr);
	cin >> n >> m;
	rep(i, 1, n) rep(j, 1, m) {
		char ch;
		cin >> ch;
		if (ch == 'H') moun[i] |= Bin(m - j);
	}
	rep(i, 0, (1 << m) - 1) {
		if (i & (i << 1) || i & (i << 2) || i & (i >> 1) || i & (i >> 2)) continue;
		st[++cnt] = i;
		cnt1[cnt] = CountBit(i);
	}
	// cout << cnt;
	rep(i, 1, n) {
		if (i == 1) {
			rep(j, 0, cnt) {
				if (st[j] & moun[i]) continue;
				dp[1][j][0] = cnt1[j];
			}
			continue;
		}
		if (i == 2) {
			rep(j, 0, cnt) {
				if (st[j] & moun[i]) continue;
				rep(k, 1, cnt) {
					if (st[k] & moun[i - 1] || st[k] & st[j]) continue;
					dp[2][j][k] = dp[1][k][0] + cnt1[j];
				}
			}
			continue;
		}
		rep(j, 0, cnt) {
			if (st[j] & moun[i]) continue;
			rep(k, 0, cnt) {
				if (st[k] & moun[i - 1] || st[k] & st[j]) continue;
				rep(l, 0, cnt) {
					if (st[l] & moun[i - 2] || st[l] & st[k] || st[l] & st[j]) continue;
					dp[i][j][k] = std::max(dp[i][j][k], dp[i - 1][k][l] + cnt1[j]);
				}
			}
		}
	}
	rep(i, 0, cnt) rep(j, 0, cnt)
	ans = std::max(ans, dp[n][i][j]);
	cout << ans;
	return 0;
}