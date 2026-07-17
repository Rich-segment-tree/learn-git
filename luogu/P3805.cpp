//【模板】manacher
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
const int MAXN = 1.1e7 + 10;
char ch[MAXN], c[MAXN << 1];
int r[MAXN << 1];
int n, ans;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> ch + 1;
	n = std::strlen(ch + 1);
	c[0] = '#';
	rep(i, 1, n) {
		c[2 * i - 1] = ch[i];
		c[2 * i] = '#';
	}
	int bound = 0, center = 0;
	rep(i, 0, n << 1) {
		if (i <= bound) r[i] = std::min(bound - i, r[2 * center - i]);
		while (i - r[i] >= 0 && c[i - r[i]] == c[i + r[i]]) r[i]++;
		if (i + r[i] > bound) bound = i + r[i], center = i;
	}
	rep(i, 1, n << 1) {
		ans = std::max(ans, r[i] - 1);
	}
	cout << ans;
	return 0;
}