//[SCOI2010] 序列操作
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using uint = unsigned int;
using db = double;
using ldb = long double;
using str = std::string;
using pii = std::pair<int, int>;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define il inline
#define mp make_pair
#define popb pop_back
#define popf pop_front
#define pushb push_back
#define pushf push_front
#define ft first
#define sd second
#define mem(a, b) memset(a, b, sizeof a)
#define debug(x) cerr << #x << '=' << x << ' '
#define FILE(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
//#define int ll
//#define double ldb
const int N = 1e5 + 10;
int n, m;
il int max(int a, int b, int c) {
	return max(max(a, b), c);
}
class segment_tree {
  private:
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
	struct node {
		int len, sum[2], lmax[2], rmax[2], maxn[2];
		int cov_tag, xor_tag;
		node() {
			len = sum[0] = sum[1] = lmax[0] = lmax[1] = rmax[0] = rmax[1] = maxn[0] = maxn[1] = 0;
			cov_tag = -1;
			xor_tag = 0;
		}
		il node operator + (const node &b) const {
			node res;
			res.len = len + b.len;
			rep(i, 0, 1)
			res.sum[i] = sum[i] + b.sum[i],
			             res.lmax[i] = lmax[i],
			                           res.rmax[i] = b.rmax[i];
			rep(i, 0, 1) if (maxn[i] == len) res.lmax[i] += b.lmax[i];
			rep(i, 0, 1) if (b.maxn[i] == b.len) res.rmax[i] += rmax[i];
			rep(i, 0, 1) res.maxn[i] = max(maxn[i], b.maxn[i], rmax[i] + b.lmax[i]);
			return res;
		}
	} t[N << 2];
	il void Apply_cov(int p, int c) {
		t[p].cov_tag = c;
		t[p].xor_tag = 0;
		t[p].sum[c] = t[p].lmax[c] = t[p].rmax[c] = t[p].maxn[c] = t[p].len;
		c ^= 1;
		t[p].sum[c] = t[p].lmax[c] = t[p].rmax[c] = t[p].maxn[c] = 0;
	}
	il void Apply_xor(int p) {
		swap(t[p].sum[0], t[p].sum[1]);
		swap(t[p].lmax[0], t[p].lmax[1]);
		swap(t[p].rmax[0], t[p].rmax[1]);
		swap(t[p].maxn[0], t[p].maxn[1]);
		if (t[p].cov_tag != -1) t[p].cov_tag ^= 1;
		else t[p].xor_tag ^= 1;
	}
	il void Push_down(int p, int l, int r) {
		if (t[p].cov_tag != -1) {
			Apply_cov(ls, t[p].cov_tag);
			Apply_cov(rs, t[p].cov_tag);
			t[p].cov_tag = -1;
		}
		if (t[p].xor_tag != 0) {
			Apply_xor(ls);
			Apply_xor(rs);
			t[p].xor_tag = 0;
		}
	}
  public:
	il void build_tree(int p, int l, int r) {
		if (l == r) {
			int x;
			cin >> x;
			t[p].sum[x] = t[p].lmax[x] = t[p].rmax[x] = t[p].maxn[x] = 1;
			t[p].len = 1;
			return;
		}
		build_tree(ls, l, mid);
		build_tree(rs, mid + 1, r);
		t[p] = t[ls] + t[rs];
	}
	il void modify(int p, int l, int r, int x, int y, int c) {
		if (x <= l && r <= y) {
			if (c == 0 || c == 1) Apply_cov(p, c);
			if (c == 2) Apply_xor(p);
			return;
		}
		Push_down(p, l, r);
		if (x <= mid) modify(ls, l, mid, x, y, c);
		if (y > mid) modify(rs, mid + 1, r, x, y, c);
		t[p] = t[ls] + t[rs];
	}
	il node query(int p, int l, int r, int x, int y) {
		if (x <= l && r <= y)
			return t[p];
		Push_down(p, l, r);
		if (y <= mid) return query(ls, l, mid, x, y);
		if (x > mid) return query(rs, mid + 1, r, x, y);
		return query(ls, l, mid, x, y) + query(rs, mid + 1, r, x, y);
	}
#undef mid
#undef ls
#undef rs
} T;
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	cin >> n >> m;
	T.build_tree(1, 1, n);
	while (m--) {
		int opt, l, r;
		cin >> opt >> l >> r;
		++l, ++r;
		if (opt == 0) T.modify(1, 1, n, l, r, 0);
		if (opt == 1) T.modify(1, 1, n, l, r, 1);
		if (opt == 2) T.modify(1, 1, n, l, r, 2);
		if (opt == 3) cout << T.query(1, 1, n, l, r).sum[1] << '\n';
		if (opt == 4) cout << T.query(1, 1, n, l, r).maxn[1] << '\n';
	}
	return 0;
}
