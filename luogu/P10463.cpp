//Interval GCD
#define LOCAL
#include <bits/stdc++.h>
using namespace std;
#define il inline
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef string str;
#define mem(a,b) memset(a,b,sizeof(a))
#define rep(i,x,y) for(int i=(x);i<=(y);i++)
#define pre(i,x,y) for(int i=(x);i>=(y);i--)
#define debug(x) cerr<<#x<<'='<<x<<' '
#define sc scanf
#define pr printf
#define int ll

//ifstream is(".in",ios::in);
//ofstream os(".out",ios::out);
//#define cin is
//#define cout os

namespace IO {
#ifndef LOCAL
const int Z = 1 << 20;
char buf[Z], *p1 = buf, *p2 = buf, obuf[Z], *p3 = obuf;
#define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,Z,stdin),p1==p2)?EOF:*p1++)
#define flush() (fwrite(obuf,p3-obuf,1,stdout))
#define pc(x) ((p3-obuf<Z)?(*p3++=x):(flush(),p3=obuf,*p3++=x))
class Flush {public: ~Flush() {flush();}} _;
#else
#define gc() getchar()
#define pc(x) putchar(x)
#endif
il char re(char &c) {do c = gc(); while (isspace(c)); return c;}
il void write(const char c) {pc(c); return;}
il void re(char *c) {char ch; re(ch); do *(c++) = ch; while (!isspace(ch = gc()) && ~ch); return;}
il void write(const char *c) {while (*c)pc(*(c++)); return;}
il str re(str &s) {char ch[100]; re(ch), s = ch; return s;}
il void write(const str s) {int len = s.length(); for (int i = 0; i < len; i++)pc(s[i]); return;}
template<typename t1>il t1 re(t1 &x) {x = 0; bool f(0); char c = gc(); while (!isdigit(c))f ^= (c == '-'), c = gc(); while (isdigit(c))x = (x << 1) + (x << 3) + c - 48, c = gc(); return f ? x = (~x + 1) : x;}
template<typename t1>il void write(t1 x) {x < 0 ? x = -x, pc('-') : 0; short Stack[65], top(0); do Stack[++top] = x % 10, x /= 10; while (x); while (top) pc(Stack[top--] + '0'); return;}
template<typename t1, typename ...t2>il void re(t1 &x, t2&...y) {re(x), re(y...); return;}
template<typename t1, typename ...t2>il void write(t1 x, t2...y) {write(x), pc(' '), write(y...), pc(' '), sizeof...(y) ^ 1 ? 0 : pc('\n'); return;}
} using namespace IO;
const int N = 500010;
int n, t;
int a[N], b[N];
il int gcd(int a, int b) {
	if (a < 0)a = -a;
	if (b < 0)b = -b;
	return b ? gcd(b, a % b) : a;
}
struct Segment_Tree { //线段树
	struct node {
		int data;
		node() {
			data = 0;
		}
	} t[N << 2];
#define mid ((l+r)>>1)
#define ls (k<<1)
#define rs (k<<1|1)

	il void push_up(int k) {
		t[k].data = gcd(t[ls].data, t[rs].data);
		return;
	}
	il void build_tree(int k, int l, int r, int *a) { //建树
		if (l == r) {
			t[k].data = a[l];
			return;
		}
		build_tree(ls, l, mid, a);
		build_tree(rs, mid + 1, r, a);
		push_up(k);
		return;
	}
	il void modify_add(int k, int l, int r, int x, int v) { //单点加
		if (r < x || l > x)
			return;
		if (l == r) {
			t[k].data += v;
			return;
		}
		if (x <= mid) modify_add(ls, l, mid, x, v);
		else modify_add(rs, mid + 1, r, x, v);
		push_up(k);
		return;
	}
	il int query(int k, int l, int r, int x, int y) {
		if (x <= l && r <= y)
			return t[k].data;
		if (l > y || r < x)
			return 0;
		return gcd(query(ls, l, mid, x, y), query(rs, mid + 1, r, x, y));
	}
#undef mid
#undef ls
#undef rs
} STree;
struct Binary_Index_Tree { //树状数组
	int t[N];

	Binary_Index_Tree() {
		init();
	}
	il void init() {
		memset(t, 0, sizeof(t));
		return;
	}
	il int lowbit(int x) {
		return x & (-x);
	}
	il void add(int x, int v) { //将x的位置加上v
		while (x <= n) {
			t[x] += v;
			x += lowbit(x);
		}
		return;
	}
	il int sum(int x) { //1~x的和
		int res = 0;
		while (x) {
			res += t[x];
			x -= lowbit(x);
		}
		return res;
	}
} BTree;

signed main() {
	re(n, t);
	rep(i, 1, n) {
		re(a[i]);
		b[i] = a[i] - a[i - 1];
		BTree.add(i, b[i]);
	}
	STree.build_tree(1, 1, n, b);
	while (t--) {
		char op;
		int x, y;
		re(op, x, y);
		if (op == 'Q')
			write(gcd(BTree.sum(x), STree.query(1, 1, n, x + 1, y))), pc('\n');
		else {
			int z;
			re(z);
			BTree.add(x, z), BTree.add(y + 1, -z);
			STree.modify_add(1, 1, n, x, z), STree.modify_add(1, 1, n, y + 1, -z);
		}
	}
	return 0;
}

