//С�׹乫԰
#include <bits/stdc++.h>
using std::cin;
using std::cout;
using std::ios;
using ll = long long;
using ull = unsigned long long;
using uint = unsigned int;
using db = double;
using ldb = long double;
using str = std::string;
using pii = std::pair<int, int>;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define mp make_pair
#define popb pop_back
#define popf pop_front
#define pushb push_back
#define pushf push_front
#define ft first
#define sd second
#define Mem(a, b) memset(a, b, sizeof a)
#define Copy(a, b) memcpy(a, b, sizeof b)
#define Debug(x) cerr << #x << '=' << x << ' '
#define File(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
// #define int ll
// #define double ldb
const int MAXN = 5e5 + 10;
int n, m, a[MAXN];
template<typename Tp, const int N>
class SegmentTree {
  public:
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
	struct Node {
		Tp sum, lmax, rmax, max;
		Node(): sum(0), lmax(0), rmax(0), max(0) {}
		Node operator + (const Node &b) const {
			Node res;
			res.sum = sum + b.sum;
			res.lmax = std::max(lmax, sum + b.lmax);
			res.rmax = std::max(b.rmax, b.sum + rmax);
			res.max = std::max({max, b.max, rmax + b.lmax});
			return res;
		}
	} t[N << 2];
	void BuildTree(int p, int l, int r, Tp *a) {
		if (l == r) {
			t[p].sum = t[p].lmax = t[p].rmax = t[p].max = a[l];
			return;
		}
		BuildTree(lson, a);
		BuildTree(rson, a);
		t[p] = t[ls] + t[rs];
	}
	void Modify(int p, int l, int r, int x, Tp v) {
		if (l == r) {
			t[p].sum = t[p].lmax = t[p].rmax = t[p].max = v;
			return;
		}
		if (x <= mid) Modify(lson, x, v);
		else Modify(rson, x, v);
		t[p] = t[ls] + t[rs];
	}
	Node Query(int p, int l, int r, int x, int y) {
		if (x <= l && r <= y) return t[p];
		if (y <= mid) return Query(lson, x, y);
		if (x > mid) return Query(rson, x, y);
		return Query(lson, x, y) + Query(rson, x, y);
	}
};
SegmentTree<int, MAXN> T;
int main() {
	// cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	rep(i, 1, n) cin >> a[i];
	T.BuildTree(1, 1, n, a);
	while (m--) {
		int k, x, y;
		cin >> k >> x >> y;
		if (k == 1) {
			if (x > y) std::swap(x, y);
			cout << T.Query(1, 1, n, x, y).max << '\n';
		}
		if (k == 2) T.Modify(1, 1, n, x, y);
	}
	return 0;
}