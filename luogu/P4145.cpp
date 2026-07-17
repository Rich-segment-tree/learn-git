//上帝造题的七分钟 2 / 花神游历各国
#include <bits/stdc++.h>
using namespace std;
#define il inline
typedef long long ll;
const ll O = 1 << 21;
char buf[O], *p1 = buf, *p2 = buf, obuf[O], *p3 = obuf;
#define gc() p1==p2&&(p2=(p1=buf)+fread(buf,1,O,stdin),p1==p2)?EOF:*p1++
#define pc(x) (p3-obuf<O)?(*p3++=x):(fwrite(obuf,p3-obuf,1,stdout),p3=obuf,*p3++=x)
#define write fwrite(obuf,p3-obuf,1,stdout);
#define int ll
il int re() {int s = 0, w = 1; char c = gc(); while (!isdigit(c)) {if (c == '-')w = -1; c = gc();} while (isdigit(c)) {s = (s << 1) + (s << 3) + c - 48; c = gc();} return s * w;}
il void p(ll x) {if (x < 0) {pc('-'); x = -x;} if (x >= 10)p(x / 10); pc(x % 10 + 48);}
const int N = 5e5+10;
int n, a[N], m;
ll tree[N << 2];
bitset < N << 2 > f;
il void build_tree(int k, int l, int r) {
	if (l == r) {
		tree[k] = a[l];
		if (tree[k] == 1 || tree[k] == 1) f[k] = 1;
		return;
	}
	int mid = (l + r) >> 1, ls = k << 1, rs = k << 1 | 1;
	build_tree(ls, l, mid);
	build_tree(rs, mid + 1, r);
	f[k] = (f[ls] & f[rs]);
	tree[k] = tree[ls] + tree[rs];
	return;
}

il void sqrt(int k, int l, int r, int x, int y) {
	if (f[k]) return;
	if (l == r && x <= l && r <= y) {
		tree[k] = sqrt(tree[k]);
		if (tree[k] == 0 || tree[k] == 1) f[k] = 1;
		return;
	}
	int mid = (l + r) >> 1, ls = k << 1, rs = k << 1 | 1;
	if (x <= mid) sqrt(ls, l, mid, x, y);
	if (y > mid) sqrt(rs, mid + 1, r, x, y);
	f[k] = (f[ls] & f[rs]);
	tree[k] = tree[ls] + tree[rs];
	return;
}

il ll query(int k, int l, int r, int x, int y) {
	if (x <= l && r <= y)
		return tree[k];
	ll res = 0;
	int mid = (l + r) >> 1, ls = k << 1, rs = k << 1 | 1;
	if (x <= mid) res += query(ls, l, mid, x, y);
	if (y > mid) res += query(rs, mid + 1, r, x, y);
	return res;
}
signed main() {
	n = re();
	for (int i = 1; i <= n; i++)
		a[i] = re();
	build_tree(1, 1, n);
	m = re();
	while (m--) {
		int opt = re(), x = re(), y = re();
		if (x > y) swap(x, y);
		if (opt == 1)
			p(query(1, 1, n, x, y)), pc('\n');
		if (opt == 0)
			sqrt(1, 1, n, x, y);
	}
	write
	return 0;
}
/*
4
1 100 5 5
5
1 1 2
2 1 2
1 1 2
2 2 3
1 1 4
*/
