//【模板】字符串哈希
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
const int MAXN = 1e4 + 10;
int n;
const ull Base[2] = {257, 277};
const ull Mod[2] = {ull(1e18) + 3, ull(1e18) + 9};
ull Hash(const str &s, int flag) {
	ull res = 0;
	int len = s.size();
	rep(i, 0, len - 1)
	res = (res * Base[flag] + s[i]);
	return res;
}
struct Ha {
	ull h[2];
	bool operator == (const Ha &b) {
		return h[0] == b.h[0] && h[1] == b.h[1];
	}
	bool operator != (const Ha &b) {
		return !(*this == b);
	}
} res[MAXN];
int ans = 1;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	rep(i, 1, n) {
		str s;
		cin >> s;
		rep(j, 0, 1)
		res[i].h[j] = Hash(s, j);
	}
	std::sort(res + 1, res + n + 1, [](Ha a, Ha b) { return a.h[0] < b.h[0]; });
	rep(i, 2, n) if (res[i] != res[i - 1]) ++ans;
	cout << ans;
	return 0;
}