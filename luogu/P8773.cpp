//[���ű� 2022 ʡ A] ѡ�����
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
const int MAXN = 1e5 + 10;
int n, m, x, dp[MAXN];
std::unordered_map<int, int> ha;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m >> x;
	rep(i, 1, n) {
		int a;
		cin >> a;
		ha[a] = i;
		if (ha.find(a ^ x) != ha.end())
			dp[i] = std::max(dp[i - 1], ha[a ^ x]);
		else dp[i] = dp[i - 1];
	}
	while (m--) {
		int l, r;
		cin >> l >> r;
		if (l <= dp[r])
			cout << "yes\n";
		else cout << "no\n";
	}
	return 0;
}