//[TJOI2009] 开关
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
const int N = 100010;
int n, m;
class Segment_Tree {
  public:
	void modify_xor(int x, int y) {Modify(1, 1, n, x, y);}
	int query(int x, int y) {return Query(1, 1, n, x, y);}
  private:
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
	struct node {
		int sum, xor_tag;
		node(): sum(0), xor_tag(0) {}
	} t[N << 2];
	void Apply_xor(int p, int l, int r) {
		t[p].xor_tag ^= 1;
		t[p].sum = (r - l + 1) - t[p].sum;
	}
	void Push_up(int p) {
		t[p].sum = t[ls].sum + t[rs].sum;
	}
	void Push_down(int p, int l, int r) {
		if (t[p].xor_tag) {
			Apply_xor(ls, l, mid);
			Apply_xor(rs, mid + 1, r);
			t[p].xor_tag = 0;
		}
	}
	void Modify(int p, int l, int r, int x, int y) {
		if (r < x || y < l) return;
		if (x <= l && r <= y) {
			Apply_xor(p, l, r);
			return;
		}
		Push_down(p, l, r);
		if (x <= mid) Modify(ls, l, mid, x, y);
		if (y > mid) Modify(rs, mid + 1, r, x, y);
		Push_up(p);
	}
	int Query(int p, int l, int r, int x, int y) {
		if (r < x || y < l) return 0;
		if (x <= l && r <= y) return t[p].sum;
		Push_down(p, l, r);
		if (y <= mid) return Query(ls, l, mid, x, y);
		if (x > mid) return Query(rs, mid + 1, r, x, y);
		int res = 0;
		if (x <= mid) res += Query(ls, l, mid, x, y);
		if (y > mid) res += Query(rs, mid + 1, r, x, y);
		return res;
	}
#undef mid
#undef ls
#undef rs
};
Segment_Tree S;
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n >> m;
	while (m--) {
		int opt, a, b;
		cin >> opt >> a >> b;
		if (opt == 0) S.modify_xor(a, b);
		else cout << S.query(a, b) << '\n';
	}
	return 0;
}
