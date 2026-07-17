//色板游戏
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
int l, t, o;
template<typename T, const int N>
class segment_tree {
  private:
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
	struct node {
		T cov_tag;
		bitset<31> color;
		node() {
			cov_tag = 0;
			color.reset();
			color[1] = 1;
		}
		il node operator + (const node &b) const {
			node res;
			res.cov_tag = 0;
			res.color = color | b.color;
			return res;
		}
	} t[N << 2];
	il void Apply_cov(int p, int c) {
		t[p].cov_tag = c;
		t[p].color.reset();
		t[p].color[c] = 1;
	}
	il void Push_down(int p) {
		if (t[p].cov_tag != 0) {
			Apply_cov(ls, t[p].cov_tag);
			Apply_cov(rs, t[p].cov_tag);
			t[p].cov_tag = 0;
		}
	}
  public:
	il void modify(int p, int l, int r, int x, int y, int c) {
		if (x <= l && r <= y) {
			Apply_cov(p, c);
			return;
		}
		Push_down(p);
		if (x <= mid) modify(ls, l, mid, x, y, c);
		if (y > mid) modify(rs, mid + 1, r, x, y, c);
		t[p] = t[ls] + t[rs];
	}
	il node query(int p, int l, int r, int x, int y) {
		if (x <= l && r <= y)
			return t[p];
		Push_down(p);
		if (y <= mid) return query(ls, l, mid, x, y);
		if (x > mid) return query(rs, mid + 1, r, x, y);
		return query(ls, l, mid, x, y) + query(rs, mid + 1, r, x, y);
	}
};
segment_tree<int, N> T;
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	cin >> l >> t >> o;
	while (o--) {
		char c;
		int a, b, d;
		cin >> c >> a >> b;
		if (a > b) swap(a, b);
		if (c == 'C') {
			cin >> d;
			T.modify(1, 1, l, a, b, d);
		}
		if (c == 'P')
			cout << T.query(1, 1, l, a, b).color.count() << '\n';
	}
	return 0;
}
