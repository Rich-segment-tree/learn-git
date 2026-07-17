//[国家集训队] 数颜色 / 维护队列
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
const int MAXN = 133333 + 10;
int a[MAXN], n, m, blo;
struct Que {
	int l, r, id, t, ans;
	bool operator < (const Que &oth) const {
		if (l / blo != oth.l / blo) return l / blo < oth.l / blo;
		else if (r / blo != oth.r / blo) return r / blo < oth.r / blo;
		else return t < oth.t;
	}
} q[MAXN];
struct Oper {
	int p, x;
} o[MAXN];
int qcnt, ocnt;
int tong[int(1e6 + 10)], res;
void Add(int i) {
	if (tong[i] == 0) ++res;
	++tong[i];
}
void Del(int i) {
	--tong[i];
	if (tong[i] == 0) --res;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	blo = std::pow(n, 2 / 3.0);
	rep(i, 1, n) cin >> a[i];
	rep(i, 1, m) {
		char opt;
		int x, y;
		cin >> opt >> x >> y;
		if (opt == 'Q')
			q[++qcnt] = {x, y, qcnt, ocnt, 0};
		else o[++ocnt] = {x, y};
	}
	std::sort(q + 1, q + qcnt + 1);
	int l = 1, r = 0, last = 0;
	rep(i, 1, qcnt) {
		while (l > q[i].l) Add(a[--l]);
		while (r < q[i].r) Add(a[++r]);
		while (l < q[i].l) Del(a[l++]);
		while (r > q[i].r) Del(a[r--]);
		while (last < q[i].t) {
			++last;
			if (l <= o[last].p && o[last].p <= r) {
				Add(o[last].x);
				Del(a[o[last].p]);
			}
			std::swap(o[last].x, a[o[last].p]);
		}
		while (last > q[i].t) {
			if (l <= o[last].p && o[last].p <= r) {
				Add(o[last].x);
				Del(a[o[last].p]);
			}
			std::swap(o[last].x, a[o[last].p]);
			--last;
		}
		q[i].ans = res;
	}
	std::sort(q + 1, q + qcnt + 1, [&](Que & a, Que & b) {
		return a.id < b.id;
	});
	rep(i, 1, qcnt) cout << q[i].ans << '\n';
	return 0;
}