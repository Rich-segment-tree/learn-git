//【模板】三维偏序（陌上花开）
#include <bits/stdc++.h>
using std::cin;
using std::cout;
using std::max;
using std::min;
using std::swap;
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
#define tplTpArgs template<typename Tp, typename Args>
#define il inline
#define cil constexpr inline
tplTpArgs il void Max(Tp &x, Args y) { if (x < y) x = y; }
tplTpArgs il void Min(Tp &x, Args y) { if (x > y) x = y; }
const ll P = 1e9 + 7;
tplTpArgs il void ModAdd(Tp &x, Args y) { x += y; if (x >= P) x -= P; if (x < 0) x += P; }
tplTpArgs il void ModSub(Tp &x, Args y) { x -= y; if (x < 0) x += P; }
tplTpArgs il void ModMul(Tp &x, Args y) { (x *= y) %= P; if (x < 0) x += P; }
// #define int ll
// #define double ldb
const int MAXN = 1e5 + 10, MAXK = 2e5 + 10;
int n, k;
class BIT {
	int t[MAXK];
	int LowBit(int x) { return x & (-x); }
  public:
	void Add(int p, int v) {
		for (; p <= MAXK - 10; p += LowBit(p))
			t[p] += v;
	}
	int Sum(int p) {
		int res = 0;
		for (; p; p -= LowBit(p))
			res += t[p];
		return res;
	}
} T;
struct Node {
	int a, b, c;
	int ans, cnt;
	bool operator == (const Node &oth) const {
		return a == oth.a && b == oth.b && c == oth.c;
	}
} a[MAXN], b[MAXN];
int cnt;
void CDQ(int l, int r) {
	if (l == r) return;
	int mid = (l + r) >> 1;
	CDQ(l, mid), CDQ(mid + 1, r);
	auto cmp = [&](Node & x, Node & y) -> auto {
		return (x.b != y.b ? x.b < y.b : x.c < y.c);
	};
	std::sort(a + l, a + mid + 1, cmp);
	std::sort(a + mid + 1, a + r + 1, cmp);
	int i = l, j = mid + 1;
	for (; j <= r; ++j) {
		while (i <= mid && a[i].b <= a[j].b)
			T.Add(a[i].c, a[i].cnt), ++i;
		a[j].ans += T.Sum(a[j].c);
	}
	--i; // i 指向的是合法的后一个
	// 不敢 memset 一次 O(n)，如果用了好好写的 CDQ 不就成 O(n^2) 了吗
	rep(k, l, i) T.Add(a[k].c, -a[k].cnt);
}
int tong[MAXN];
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> k;
	rep(i, 1, n) cin >> b[i].a >> b[i].b >> b[i].c;
	std::sort(b + 1, b + n + 1, [&](Node & x, Node & y) {
		if (x.a != y.a) return x.a < y.a;
		if (x.b != y.b) return x.b < y.b;
		return x.c < y.c;
	}); // 对 a b c 严格排序，不能出现 x < y 和 y < x 同时成立的情况
	int w = 0;
	rep(i, 1, n) { // 去重并记录相同的个数。
		++w;
		if (i < n && b[i] == b[i + 1]) continue;
		a[++cnt] = b[i];
		a[cnt].cnt = w;
		w = 0;
	}
	CDQ(1, cnt); // 只能维护严格小于
	rep(i, 1, cnt)
	tong[a[i].ans + a[i].cnt - 1] += a[i].cnt; // 相同数字间还可以贡献，有 a[i].cnt 个相同的
	rep(i, 0, n - 1) cout << tong[i] << '\n';
	return 0;
}