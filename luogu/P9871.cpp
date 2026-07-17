//[NOIP2023] 天天爱打卡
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
#define int ll
// #define double ldb
const int MAXM = 2e5 + 10;
int c, t, n, m, k, d;
int dp[MAXM];
int lsh[MAXM], ln;
struct Challenge {
	int x, y, v;
} ch[MAXM];
template<typename Tp, const int N>
class SegmentTree {
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
  private:
	struct Node {
		int val, addtag;
	} t[N << 2];
  public:
	void Clear() { Mem(t, 0); }
	void BuildTree(int p, int l, int r) {
		t[p] = {0, 0};
		if (l == r) return;
		BuildTree(lson);
		BuildTree(rson);
		t[p].val = std::max(t[ls].val, t[rs].val);
	}
	void Add(int p, int v) {
		t[p].val += v;
		t[p].addtag += v;
	}
	void PushDown(int p) {
		if (t[p].addtag != 0) {
			Add(ls, t[p].addtag);
			Add(rs, t[p].addtag);
			t[p].addtag = 0;
		}
	}
	void Modify(int p, int l, int r, int x, int y, int v) {
		if (l > r || x > y) return;
		if (x <= l && r <= y) {
			Add(p, v);
			return;
		}
		PushDown(p);
		if (x <= mid) Modify(lson, x, y, v);
		if (y > mid) Modify(rson, x, y, v);
		t[p].val = std::max(t[ls].val, t[rs].val);
	}
	Tp Query(int p, int l, int r, int x, int y) {
		if (l > r || x > y) return 0;
		if (x <= l && r <= y) return t[p].val;
		PushDown(p);
		Tp res = INT_MIN;
		if (x <= mid) res = std::max(res, Query(lson, x, y));
		if (y > mid) res = std::max(res, Query(rson, x, y));
		return res;
	}
#undef ls
#undef rs
#undef mid
#undef lson
#undef rson
};
SegmentTree<int, MAXM> T;
int Rank(int x) {
	return std::lower_bound(lsh + 1, lsh + ln + 1, x) - lsh;
}
std::vector<std::pair<ll, ll> > p[MAXM];
void Solve() {
	rep(i, 0, ln) p[i].clr();
	Mem(dp, 0), Mem(lsh, 0), ln = 0;
	T.Clear();
	cin >> n >> m >> k >> d;
	rep(i, 1, m) {
		int tmp;
		cin >> ch[i].y >> tmp >> ch[i].v;
		ch[i].x = ch[i].y - tmp + 1;
		lsh[(i << 1) - 1] = ch[i].x;
		lsh[(i << 1)] = ch[i].y;
	}
	std::sort(lsh + 1, lsh + 2 * m + 1);
	ln = std::unique(lsh + 1, lsh + 2 * m + 1) - (lsh + 1);
	T.BuildTree(1, 1, ln);
	rep(i, 1, m) {
		ch[i].x = Rank(ch[i].x), ch[i].y = Rank(ch[i].y);
		p[ch[i].y].pb({ch[i].x, ch[i].v});
	}
	auto get = [&](int p) {
		return p >= 0 ? dp[p] : 0;
	};
	rep(i, 1, ln) {
		for (auto y : p[i]) T.Modify(1, 1, ln, 1, y.ft, y.sd);
		int j = Rank(lsh[i] - k + 1);
		dp[i] = std::max(dp[i], T.Query(1, 1, ln, j, i - 1)) - lsh[i] * d - d;
		int pos = i - 2;
		if (lsh[i - 1] != lsh[i] - 1) pos = i - 1;
		dp[i] = std::max(dp[i], T.Query(1, 1, ln, i, i) + get(pos) - d);
		dp[i] = std::max(dp[i], dp[i - 1]);
		T.Modify(1, 1, ln, i, i, get(pos) + lsh[i] * d);
	}
	cout << dp[ln] << '\n';
}
signed main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> c >> t;
	while (t--) Solve();
	return 0;
}