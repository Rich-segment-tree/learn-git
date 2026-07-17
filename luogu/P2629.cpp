//好消息，坏消息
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
const int N = 2e6 + 10;
int n, m;
ll a[N], s[N << 1];
deque<ll> de;
int ans;
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	cin >> n;
	rep(i, 1, n) cin >> a[i];
	rep(i, 1, n - 1) a[i + n] = a[i];
	m = (n << 1) - 1;
	rep(i, 1, m)
	s[i] = s[i - 1] + a[i];
	rep(i, 1, m) {
		while (!de.empty() && de.front() < max(i - n + 1, 1))
			de.popf();
		while (!de.empty() && s[de.back()] >= s[i])
			de.popb();
		de.pushb(i);
		if (i - n + 1 > 0 && s[de.front()] - s[i - n] >= 0) ++ans;
	}
	cout << ans;
	return 0;
}
