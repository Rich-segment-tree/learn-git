//[NOIP2022] 喵了个喵
#include <bits/stdc++.h>
using std::cin;
using std::cout;
using ll = long long;
using ull = unsigned long long;
using uint = unsigned int;
using db = double;
using ldb = long double;
using str = std::string;
using pii = std::pair<int, int>;
using pll = std::pair<ll, ll>;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define mp make_pair
#define ft first
#define sd second
#define ppb pop_back
#define ppf pop_front
#define pb push_back
#define pf push_front
#define eb emplace_back
#define ef emplace_front
#define clr clear
#define ins insert
#define ers erase
#define Mem(a, b) memset(a, b, sizeof a)
#define Copy(a, b) memcpy(a, b, sizeof b)
#define Debug(x) std::cerr << #x << '=' << x << ' '
#define File(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
// #define int ll
// #define double ldb
const int MAXN = 310, MAXM = 2e6 + 10, MAXK = MAXN << 1;
int t, n, k, m, a[MAXM];
struct Answer {
	int opt, s1, s2;
};
std::queue<Answer> ans;
void Solve1() {
	int top1[MAXN], top2[MAXN];
	Mem(top1, 0), Mem(top2, 0);
	rep(i, 1, m) {
		int x = (a[i] + 1) / 2;
		if (top1[x] == a[i]) {
			ans.push({1, n, 0});
			ans.push({2, x, n});
			top1[x] = top2[x];
			top2[x] = 0;
			continue;
		}
		else {
			ans.push({1, x, 0});
			if (top2[x] == a[i]) top2[x] = 0;
			else if (top1[x] == 0) top1[x] = a[i];
			else top2[x] = a[i];
		}
	}
}
void Solve2() {
	std::deque<int> s[MAXN];
	int home[MAXK]; Mem(home, 0);
	std::queue<int> q;
	int kong = n;
	auto Insert = [&](int x, int t) {
		ans.push({1, x, 0});
		if (!s[x].empty() && s[x].back() == t) {
			s[x].ppb();
			if (x != kong && s[x].size() < 2)
				q.push(x);
			home[t] = 0;
		}
		else {
			s[x].pb(t);
			home[t] = x;
		}
	};
	auto Remove = [&](int x, int y) {
		ans.push({2, x, y});
		home[s[x].front()] = 0;
		s[x].ppf(), s[y].ppf();
		if (s[x].size() < 2) q.push(x);
		// 很明显 y = kong，那个拿来用的空栈不能 push 进去
	};
	rep(i, 1, n - 1) q.push(i), q.push(i);
	rep(i, 1, m) {
		int x = home[a[i]];
		if (x != 0) {
			if (s[x].size() == 1)
				Insert(x, a[i]);
			else if (s[x].back() == a[i])
				Insert(x, a[i]);
			else {
				Insert(kong, a[i]);
				Remove(x, kong);
			}
			continue;
		}
		if (!q.empty()) {
			x = q.front(); q.pop();
			Insert(x, a[i]);
			continue;
		}
		// 找到底部最早出来的栈 x  暴力找不会有交叉 保证复杂度O(m)
		for (int j = i + 1; ; ++j) {
			if (a[j] == a[i]) break;
			if (s[home[a[j]]].front() == a[j]) {
				x = home[a[j]];
				break;
			}
		}
		if (x == 0)
			Insert(kong, a[i]);
		else {
			int v = s[x].front(), w = s[x].back();
			for (int j = i + 1; ; ++j) {
				if (a[j] == v) {
					Insert(x, a[i]);
					break;
				}
				if (a[j] == w) {
					Insert(kong, a[i]);
					q.push(kong);
					kong = x;
					break;
				}
			}
		}
	}
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> t;
	while (t--) {
		cin >> n >> m >> k;
		rep(i, 1, m) cin >> a[i];
		while (!ans.empty()) ans.pop();
		if (k == 2 * n - 2)
			Solve1();
		else Solve2();
		cout << ans.size() << '\n';
		while (!ans.empty()) {
			auto[opt, x, y] = ans.front(); ans.pop();
			if (opt == 1)
				cout << "1 " << x << '\n';
			else cout << "2 " << x << ' ' << y << '\n';
		}
	}
	return 0;
}