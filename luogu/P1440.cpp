//求m区间内的最小值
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
int a[N];
deque<int> de;
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	cin >> n >> m;
	rep(i, 1, n) cin >> a[i];
	cout << 0 << '\n';
	rep(i, 1, n - 1) {
		while (!de.empty() && a[de.back()] >= a[i])
			de.popb();
		de.pushb(i);
		while (!de.empty() && de.front() <= i - m)
			de.popf();
		cout << (de.empty() ? 0 : a[de.front()]) << '\n';
	}
	return 0;
}
