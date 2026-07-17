//[TJOI2018] 数学计算
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define il inline
#define mem(a, b) memset(a, b, sizeof a)
#define debug(x) cerr << #x << '=' << x << ' '
#define FILE(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
const int N = 1e5 + 10;
int t, Q, M;
template<typename T, const int N>
class segment_tree {
  private:
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
	struct node {
		T mul;
		il node(): mul(1) {}
		il node operator + (const node &b) {
			node res;
			res.mul = mul * b.mul % M;
			return res;
		}
	} t[N << 2];
  public:
	il void build_tree(int p, int l, int r) {
		if (l == r) {
			t[p].mul = 1;
			return;
		}
		build_tree(ls, l, mid);
		build_tree(rs, mid + 1, r);
		t[p] = t[ls] + t[rs];
	}
	il void modify(int p, int l, int r, int x, T v) {
		if (l == r) {
			t[p].mul = v % M;
			return;
		}
		if (x <= mid) modify(ls, l, mid, x, v);
		else modify(rs, mid + 1, r, x, v);
		t[p] = t[ls] + t[rs];
	}
	il T query() {
		return t[1].mul % M;
	}
};
segment_tree<ll, N> T;
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	cin >> t;
	while (t--) {
		cin >> Q >> M;
		T.build_tree(1, 1, Q);
		rep(i, 1, Q) {
			int op, m;
			cin >> op >> m;
			if (op == 1)
				T.modify(1, 1, Q, i, m);
			else
				T.modify(1, 1, Q, m, 1);
			cout << T.query() << '\n';
		}
	}
	return 0;
}
