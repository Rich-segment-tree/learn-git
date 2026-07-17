//[蓝桥杯 2015 国 B] 密文搜索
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
str s;
int n;
std::unordered_map<str, int> cnt;
int ans;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> s >> n;
	rep(i, 1, n) {
		str s1;
		cin >> s1;
		std::sort(s1.begin(), s1.end());
		++cnt[s1];
	}
	int len = s.size() - 8;
	rep(i, 0, len) {
		str x = s.substr(i, 8);
		sort(x.begin(), x.end());
		ans += cnt[x];
	}
	cout << ans;
	return 0;
}