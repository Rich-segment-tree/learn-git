//发射站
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
#define il inline
#define mp make_pair
#define popb pop_back
#define popf pop_front
#define pushb push_back
#define pushf push_front
#define ft first
#define sd second
#define mem(a, b) memset(a, b, sizeof a)
#define debug(x) cerr << #x << '=' << x << ' '
#define FILE(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
//#define int ll
//#define double ldb
const int N = 1e6 + 10;
int n;
int h[N], v[N];
int gett[N], ans;
stack<int> stk;
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	cin >> n;
	rep(i, 1, n) cin >> h[i] >> v[i];
	rep(i, 1, n) {
		while (!stk.empty() && h[stk.top()] < h[i]) {
			gett[i] += v[stk.top()];
			stk.pop();
		}
		if (!stk.empty())
			gett[stk.top()] += v[i];
		stk.push(i);
	}
	rep(i, 1, n) ans = max(ans, gett[i]);
	cout << ans;
	return 0;
}
