//�����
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
const int MAXN = 5e5 + 10, MAXM = 5e5 + 10;
int n, m, k;
ll dp[MAXM];
std::vector<pii> vec[MAXM];
std::multiset<int> s;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m >> k;
	rep(i, 1, n) {
		int l, r, w;
		cin >> l >> r >> w;
		if (l + k - 1 > r) continue;
		vec[l + k - 1].push_back({w, 1});
		vec[r + 1].push_back({w, -1});
	}
	rep(i, k, m) {
		for (auto v : vec[i]) {
			if (v.sd == 1)
				s.insert(v.ft);
			else
				s.erase(s.find(v.ft));
		}
		if (s.empty()) dp[i] = dp[i - 1];
		else dp[i] = std::max(dp[i - 1], dp[i - k] + *s.rbegin());
	}
	cout << dp[m];
	return 0;
}