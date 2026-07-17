#include <bits/stdc++.h>
using std::cin; using std::cout;

const int MAXN = 5e4 + 10;
int n, m, c[MAXN];
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
struct Segt {
	struct Node {
		int mx, clo;
		Node() { mx = clo = 0; }
	} t[MAXN << 2];
	Node Merge(const Node &l, const Node &r) {
		if (l.mx >= r.mx) return l;
		else return r;
	}
	void BuildTree(int p, int l, int r) {
		if (l == r) {
			t[p].mx = 0;
			t[p].clo = l;
			return;
		}
		BuildTree(lson); BuildTree(rson);
		t[p] = Merge(t[ls], t[rs]);
	}
	void Modify(int p, int l, int r, int x, int v) {
		if (l == r) {
			t[p].mx += v;
			return;
		}
		if (x <= mid) Modify(lson, x, v);
		else Modify(rson, x, v);
		t[p] = Merge(t[ls], t[rs]);
	}
} T;
const int blo = std::sqrt(MAXN);
struct Que {
	int l, r, id;
	bool operator < (const Que &oth) {
		int bll = l / blo, obll = oth.l / blo;
		if (bll != obll) return bll < obll;
		return (bll & 1) ? r < oth.r : r > oth.r;
	}
};
std::vector<Que> ask;
int ans[MAXN];
void Add(int pos) {
	T.Modify(1, 1, 5e4, c[pos], 1);
}
void Del(int pos) {
	T.Modify(1, 1, 5e4, c[pos], -1);
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	for (int i = 1; i <= n; ++i) cin >> c[i];
	T.BuildTree(1, 1, 5e4);
	for (int i = 1; i <= m; ++i) {
		int s, t; cin >> s >> t;
		ask.push_back({s, t, i});
	}
	std::sort(ask.begin(), ask.end());
	int l = 1, r = 0;
	for (auto &que : ask) {
		while (l > que.l) Add(--l);
		while (r < que.r) Add(++r);
		while (l < que.l) Del(l++);
		while (r > que.r) Del(r--);
		auto node = T.t[1];
		if (2 * node.mx > (r - l + 1)) ans[que.id] = node.clo;
		else ans[que.id] = 0;
	}
	for (int i = 1; i <= m; ++i) cout << ans[i] << '\n';
	return 0;
}
