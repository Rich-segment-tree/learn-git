// [国家集训队] 小 Z 的袜子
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
#define tplTp template<typename Tp>
#define il inline
#define cil constexpr inline
// #define int ll
// #define double ldb
const int MAXN = 5e4 + 10;
int n, m, blo;
struct Que {
	int l, r, id;
	ll ans1, ans2;
	bool operator < (const Que &oth) const {
		if (l / blo != oth.l / blo) return l < oth.l;
		//return (l / blo) & 1 ? r < oth.r : r > oth.r;
		return r < oth.r;
	}
} a[MAXN];
int c[MAXN];
tplTp Tp Gcd(Tp a, Tp b) {
	for (; b; a %= b, std::swap(a, b));
	return a;
}
ll sum, cnt[MAXN];
void Add(int i) {
	sum += cnt[i];
	++cnt[i];
}
void Del(int i) {
	--cnt[i];
	sum -= cnt[i];
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	blo = std::sqrt(n);
	rep(i, 1, n) cin >> c[i];
	rep(i, 1, m) {
		cin >> a[i].l >> a[i].r;
		a[i].id = i;
	}
	std::sort(a + 1, a + m + 1);
	for (int i = 1, l = 1, r = 0; i <= m; ++i) {
		if (a[i].l == a[i].r) {
			a[i].ans1 = 0, a[i].ans2 = 1;
			continue;
		}
		while (l > a[i].l) Add(c[--l]);
		while (r < a[i].r) Add(c[++r]);
		while (l < a[i].l) Del(c[l++]);
		while (r > a[i].r) Del(c[r--]);
		a[i].ans1 = sum;
		a[i].ans2 = 1ll * (r - l + 1) * (r - l) / 2ll;
	}
	std::sort(a + 1, a + m + 1, [&](Que & a, Que & b) {
		return a.id < b.id;
	});
	rep(i, 1, m) {
		if (a[i].ans1 == 0)
			a[i].ans2 = 1;
		else {
			ll g = Gcd(a[i].ans1, a[i].ans2);
			a[i].ans1 /= g;
			a[i].ans2 /= g;
		}
		cout << a[i].ans1 << '/' << a[i].ans2 << '\n';
	}
	return 0;
}