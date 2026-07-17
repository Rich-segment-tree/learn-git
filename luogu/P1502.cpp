//���ڵ�����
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
#define mp make_pair
#define popb pop_back
#define popf pop_front
#define pushb push_back
#define pushf push_front
#define ft first
#define sd second
#define Mem(a, b) memset(a, b, sizeof a)
#define Debug(x) cerr << #x << '=' << x << ' '
#define File(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
#define int ll
const int MAXN = 1e4 + 10;
int t, n, w, h;
struct Line {
	ll x1, y1, y2, k;
	bool operator < (const Line &b) const {
		if (x1 == b.x1) return k > b.k;
		return x1 < b.x1;
	}
} l[MAXN << 1];
ll cntl, cnty, y[MAXN << 1];
ll ans;
class SegmentTree {
  private:
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
	struct Node {
		ll maxn, add_tag;
		Node(): maxn(0), add_tag(0) {}
		Node operator + (const Node &b) const {
			Node res;
			res.add_tag = 0;
			res.maxn = max(maxn, b.maxn);
			return res;
		}
	} t[MAXN << 5];
	void Add(int p, ll v) {
		t[p].add_tag += v;
		t[p].maxn += v;
	}
	void PushDown(int p) {
		if (t[p].add_tag != 0) {
			Add(ls, t[p].add_tag);
			Add(rs, t[p].add_tag);
			t[p].add_tag = 0;
		}
	}
  public:
	void Clear() { Mem(t, 0); }
	void Modify(int p, int l, int r, int x, int y, ll v) {
		if (x <= l && r <= y) {
			Add(p, v);
			return;
		}
		PushDown(p);
		if (x <= mid) Modify(lson, x, y, v);
		if (y > mid) Modify(rson, x, y, v);
		t[p] = t[ls] + t[rs];
	}
	ll Query() { return t[1].maxn; }
} T;
int Rank(int x) {
	return std::lower_bound(y + 1, y + cnty + 1, x) - y;
}
void Init() {
	T.Clear();
	Mem(l, 0), Mem(y, 0);
	cntl = cnty = ans = 0;
}
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	cin >> t;
	while (t--) {
		Init();
		cin >> n >> w >> h;
		rep(i, 1, n) {
			int a, b, c;
			cin >> a >> b >> c;
			l[++cntl] = {a, b, b + h - 1, c};
			l[++cntl] = {a + w - 1, b, b + h - 1, -c};
			y[++cnty] = b;
			y[++cnty] = b + h - 1;
		}
		sort(l + 1, l + cntl + 1);
		sort(y + 1, y + cnty + 1);
		cnty = unique(y + 1, y + cnty + 1) - y - 1;
		rep(i, 1, cntl - 1) {
			T.Modify(1, 1, cnty, Rank(l[i].y1), Rank(l[i].y2), l[i].k);
			ans = max(ans, T.Query());
		}
		cout << ans << '\n';
	}
	return 0;
}