//¡¾Ä£°å¡¿Ïß¶ÎÊ÷ 2
#include <bits/stdc++.h>
using namespace std;
#define il inline
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef string str;
#define mem(a,b) memset(a,b,sizeof(a))
#define rep(i,x,y) for(int i=x;i<=y;i++)
#define pre(i,x,y) for(int i=x;i>=y;i--)
#define average(x,y) (((x)&(y))+(((x)^(y))>>1))
#define pow2(x) ((((x)&((x)-1))==0)&&((x)!=0))
#define swap(x,y) x=x^y,y=x^y,x=x^y
#define debug(x) cerr<<#x<<'='<<x<<' '
#define gc() getchar()
#define pc(x) putchar(x)

#define int ll
#define mid ((l&r)+((l^r)>>1))
#define ls (k<<1)
#define rs (k<<1|1)

template<typename T>il void re(T &x) {x = 0; bool w = 0; char c = gc(); while (!isdigit(c)) {if (c == '-')w = 1; c = gc();} while (isdigit(c))x = (x << 1) + (x << 3) + c - 48, c = gc(); w ? x = -x : 0; return;}
template<typename T, typename ...T1>il void re(T &x, T1&...y) {re(x), re(y...); return;}
template<typename T>il void pr(T x) {if (x < 0)pc('-'), x = (~x + 1); if (x > 9)pr(x / 10); pc(x % 10 + 48); return;}
template<typename T>il T abs(T x) {int y = x >> ((sizeof(x) << 3) -1); return (x + y)^y;}

const int N = 100010;
int tree[N << 2], add[N << 2], mul[N << 2];
int a[N];
int n, m, q;
il void push_up(int k) {
	tree[k] = tree[ls] + tree[rs];
	tree[k] %= m;
	return;
}
il void Add(int k, int l, int r, int v) {
	tree[k] += (r - l + 1) * v, tree[k] %= m;
	add[k] += v, add[k] %= m;
	return;
}
il void Mul(int k, int v) {
	tree[k] *= v, tree[k] %= m;
	add[k] *= v, add[k] %= m;
	mul[k] *= v, mul[k] %= m;
	return;
}
il void push_down(int k, int l, int r) {
	if (mul[k] != 1) {
		Mul(ls, mul[k]);
		Mul(rs, mul[k]);
		mul[k] = 1;
	}
	if (add[k]) {
		Add(ls, l, mid, add[k]);
		Add(rs, mid + 1, r, add[k]);
		add[k] = 0;
	}
	return;
}
il void build_tree(int k, int l, int r) {
	mul[k] = 1;
	add[k] = 0;
	if (l == r) {
		tree[k] = a[l];
		return;
	}
	build_tree(ls, l, mid);
	build_tree(rs, mid + 1, r);
	push_up(k);
	return;
}
il void modify_add(int k, int l, int r, int x, int y, int v) {
	if (x <= l && r <= y) {
		Add(k, l, r, v);
		return;
	}
	push_down(k, l, r);
	if (x <= mid) modify_add(ls, l, mid, x, y, v);
	if (y > mid) modify_add(rs, mid + 1, r, x, y, v);
	push_up(k);
	return;
}
il void modify_mul(int k, int l, int r, int x, int y, int v) {
	if (x <= l && r <= y) {
		Mul(k, v);
		return;
	}
	push_down(k, l, r);
	if (x <= mid) modify_mul(ls, l, mid, x, y, v);
	if (y > mid) modify_mul(rs, mid + 1, r, x, y, v);
	push_up(k);
	return;
}
il int query(int k, int l, int r, int x, int y) {
	if (x <= l && r <= y)
		return tree[k] % m;
	int res = 0;
	push_down(k, l, r);
	if (x <= mid) res += query(ls, l, mid, x, y), res %= m;
	if (y > mid) res += query(rs, mid + 1, r, x, y), res %= m;
	return res % m;
}
signed main() {
	re(n, q, m);
	rep(i, 1, n)
	re(a[i]);
	build_tree(1, 1, n);
	while (q--) {
		int opt, x, y, z;
		re(opt, x, y);
		if (opt == 1) {
			re(z);
			modify_mul(1, 1, n, x, y, z);
		}
		if (opt == 2) {
			re(z);
			modify_add(1, 1, n, x, y, z);
		}
		if (opt == 3) {
			pr(query(1, 1, n, x, y) % m); pc('\n');
		}
	}
	return 0;
}
