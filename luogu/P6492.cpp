//[COCI 2010/2011 #6] STEP
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define il inline
#define mem(a, b) memset(a, b, sizeof a)
#define debug(x) cerr << #x << '=' << x << ' '
#define FILE(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
const int N = 2e5 + 10;
int n, q;
int a[N];
class segment_tree {
  private:
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
	struct node {
		int lval, rval, lmax, rmax, maxn, len;
		il node operator + (const node &b) const {
			node res;
			res.lval = lval;
			res.rval = b.rval;
			res.lmax = lmax;
			res.rmax = b.rmax;
			res.maxn = max(maxn, b.maxn);
			res.len = len + b.len;
			if (rval != b.lval) {
				res.maxn = max(res.maxn, rmax + b.lmax);
				if (lmax == len) res.lmax += b.lmax;
				if (b.rmax == b.len) res.rmax += rmax;
			}
			return res;
		}
	} t[N << 2];
  public:
	il void build_tree(int p, int l, int r) {
		if (l == r) {
			t[p] = (node) {0, 0, 1, 1, 1, 1};
			return;
		}
		build_tree(ls, l, mid);
		build_tree(rs, mid + 1, r);
		t[p] = t[ls] + t[rs];
	}
	il void modify(int p, int l, int r, int x) {
		if (l == r) {
			t[p].lval ^= 1;
			t[p].rval ^= 1;
			return;
		}
		if (x <= mid) modify(ls, l, mid, x);
		else modify(rs, mid + 1, r, x);
		t[p] = t[ls] + t[rs];
	}
	il int query() {
		return t[1].maxn;
	}
} T;
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	cin >> n >> q;
	T.build_tree(1, 1, n);
	while (q--) {
		int x;
		cin >> x;
		T.modify(1, 1, n, x);
		cout << T.query() << '\n';
	}
	return 0;
}
