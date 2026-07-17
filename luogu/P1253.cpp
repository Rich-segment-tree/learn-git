//·öËÕµÄÎÊÌâ
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef double db;
typedef long double ldb;
typedef string str;
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
#define int ll
#define double ldb
const int N = 1000010;
int n, q;
int a[N];
struct node {
	int max, add_tag, cov_tag;
} t[N << 2];
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
void apply_add(int p, int v) {
	t[p].max += v;
	t[p].add_tag += v;
}
void apply_cov(int p, int v) {
	t[p].max = v;
	t[p].cov_tag = v;
	t[p].add_tag = 0;
}
void push_up(int p) {
	t[p].max = max(t[ls].max, t[rs].max);
}
void push_down(int p) {
	if (t[p].cov_tag != LLONG_MIN) {
		apply_cov(ls, t[p].cov_tag);
		apply_cov(rs, t[p].cov_tag);
		t[p].cov_tag = LLONG_MIN;
	}
	if (t[p].add_tag != 0) {
		apply_add(ls, t[p].add_tag);
		apply_add(rs, t[p].add_tag);
		t[p].add_tag = 0;
	}
}
void build_tree(int p, int l, int r) {
	if (l == r) {
		t[p].max = a[l];
		t[p].add_tag = 0;
		t[p].cov_tag = LLONG_MIN;
		return;
	}
	build_tree(ls, l, mid);
	build_tree(rs, mid + 1, r);
	push_up(p);
	t[p].cov_tag = LLONG_MIN;
	t[p].add_tag = 0;
}
void modify_add(int p, int l, int r, int x, int y, int v) {
	if (x <= l && r <= y) {
		apply_add(p, v);
		return;
	}
	push_down(p);
	if (x <= mid) modify_add(ls, l, mid, x, y, v);
	if (y > mid) modify_add(rs, mid + 1, r, x, y, v);
	push_up(p);
}
void modify_cov(int p, int l, int r, int x, int y, int v) {
	if (x <= l && r <= y) {
		apply_cov(p, v);
		return;
	}
	push_down(p);
	if (x <= mid) modify_cov(ls, l, mid, x, y, v);
	if (y > mid) modify_cov(rs, mid + 1, r, x, y, v);
	push_up(p);
}
int query(int p, int l, int r, int x, int y) {
	if (x <= l && r <= y)
		return t[p].max;
	push_down(p);
	int res = LLONG_MIN;
	if (x <= mid) res = max(res, query(ls, l, mid, x, y));
	if (y > mid) res = max(res, query(rs, mid + 1, r, x, y));
	return res;
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n >> q;
	for (int i = 1; i <= n; ++i)
		cin >> a[i];
	build_tree(1, 1, n);
	while (q--) {
		int opt, l, r, x;
		cin >> opt >> l >> r;
		if (opt == 1) {
			cin >> x;
			modify_cov(1, 1, n, l, r, x);
		}
		if (opt == 2) {
			cin >> x;
			modify_add(1, 1, n, l, r, x);
		}
		if (opt == 3)
			cout << query(1, 1, n, l, r) << '\n';
	}
	return 0;
}


