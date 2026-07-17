//[海淀区小学组 2025] 统计数对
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
const int MAXN = 1e5 + 10;
int n, a[MAXN];
std::map<int, int> cnt;
ll ans;
inline ll Bin(int x) { return 1 << x; }
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	rep(i, 1, n) cin >> a[i];
	cnt.clr();
	rep(j, 1, n) {
		rep(x, 0, 30) {
			int ai = Bin(x) - a[j];
			if (cnt.find(ai) == cnt.end()) continue;
			ans += cnt[ai];
		}
		++cnt[a[j]];
	}
	cout << ans;
	return 0;
}