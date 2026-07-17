//无聊的数列
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define int ll
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define il inline
#define mem(a, b) memset(a, b, sizeof a)
#define debug(x) cerr << #x << '=' << x << ' '
#define FILE(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
const int N = 1e5 + 10;
int n, m;
int a[N];
template<typename T, const int N>
class segment_tree {
  private:
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
	struct node {
		T k, d;//首项 公差
		il node() {
			k = d = 0;
		}
	} t[N << 2];
	il void Modify_dengcha(int p, int k, int d) {
		t[p].k += k;
		t[p].d += d;
	}
	il void Push_down(int p, int l, int r) {
		Modify_dengcha(ls, t[p].k, t[p].d);
		Modify_dengcha(rs, t[p].k + t[p].d * (mid + 1 - l), t[p].d);
		t[p].k = t[p].d = 0;
	}
  public:
	il void modify(int p, int l, int r, int x, int y, int k, int d) {
		if (x <= l && r <= y) {
			Modify_dengcha(p, k + d * (l - x), d);
			return;
		}
		Push_down(p, l, r);
		if (x <= mid) modify(ls, l, mid, x, y, k, d);
		if (y > mid) modify(rs, mid + 1, r, x, y, k, d);
	}
	il T query(int p, int l, int r, int x) {
		if (l == r)
			return t[p].k;
		Push_down(p, l, r);
		if (x <= mid) return query(ls, l, mid, x);
		else return query(rs, mid + 1, r, x);
	}
#undef mid
#undef ls
#undef rs
};
segment_tree<int, N> Tree;
signed main() {
	//	freopen("P1438_2.in", "r", stdin);
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	cin >> n >> m;
	rep(i, 1, n) cin >> a[i];
	while (m--) {
		int opt;
		cin >> opt;
		if (opt == 1) {
			int p, q, k, d;
			cin >> p >> q >> k >> d;
			Tree.modify(1, 1, n, p, q, k, d);
		}
		else {
			int p;
			cin >> p;
			cout << a[p] + Tree.query(1, 1, n, p) << '\n';
		}
	}
	return 0;
}
