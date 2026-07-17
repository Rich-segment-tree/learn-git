#include "headers/basic.h"
//[国家集训队] 数颜色 / 维护队列
const int MAXN = 133333 + 10;
int a[MAXN], n, m, blo;
struct Que {
	int l, r, id, t, ans;
	bool operator < (const Que &oth) const {
		if (l / blo != oth.l / blo) return l / blo < oth.l / blo;
		else if (r / blo != oth.r / blo) return r / blo < oth.r / blo;
		else return t < oth.t;
	}
} q[MAXN];
struct Oper {
	int p, x;
} o[MAXN];
int qcnt, ocnt;
int tong[int(1e6 + 10)], res;
void Add(int i) {
	if (tong[i] == 0) ++res;
	++tong[i];
}
void Del(int i) {
	--tong[i];
	if (tong[i] == 0) --res;
}
int Main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	blo = std::pow(n, 2 / 3.0);
	rep(i, 1, n) cin >> a[i];
	rep(i, 1, m) {
		char opt;
		int x, y;
		cin >> opt >> x >> y;
		if (opt == 'Q')
			q[++qcnt] = {x, y, qcnt, ocnt, 0};
		else o[++ocnt] = {x, y};
	}
	std::sort(q + 1, q + qcnt + 1);
	int l = 1, r = 0, last = 0;
	rep(i, 1, qcnt) {
		while (l > q[i].l) Add(a[--l]);
		while (r < q[i].r) Add(a[++r]);
		while (l < q[i].l) Del(a[l++]);
		while (r > q[i].r) Del(a[r--]);
		while (last < q[i].t) {
			++last;
			if (l <= o[last].p && o[last].p <= r) {
				Add(o[last].x);
				Del(a[o[last].p]);
			}
			std::swap(o[last].x, a[o[last].p]); // 新旧交换，便于撤销
		}
		while (last > q[i].t) {
			if (l <= o[last].p && o[last].p <= r) {
				Add(o[last].x);
				Del(a[o[last].p]);
			}
			std::swap(o[last].x, a[o[last].p]);
			--last;
		}
		q[i].ans = res;
	}
	std::sort(q + 1, q + qcnt + 1, [&](Que & a, Que & b) {
		return a.id < b.id;
	});
	rep(i, 1, qcnt) cout << q[i].ans << '\n';
	return 0;
}