//【模板】可持久化线段树 1（可持久化数组）
//#pragma GCC optimize("Ofast")
#define LOCAL
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef double db;
typedef long double ldb;
typedef string str;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
//#define int ll
//#define double ldb
namespace IO {
#ifndef LOCAL
constexpr int Z = 1 << 25;
char buf[Z], *p1 = buf, *p2 = buf, obuf[Z], *p3 = obuf;
#define gc() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, Z, stdin), p1 == p2) ? EOF : *p1++)
#define flush() (fwrite(obuf, p3 - obuf, 1, stdout), p3 = obuf)
#define pc(x) ((p3 - obuf < Z) ? (*p3++ = x) : (flush(), *p3++ = x))
class Flush {public: ~Flush() {flush();}} _;
#else
#define gc() getchar()
#define pc(x) putchar(x)
#endif
char read(char &c) {do c = gc(); while (isspace(c)); return c;}
void write(const char c) {pc(c);}
void read(char *c) {char ch; read(ch); do *(c++) = ch; while (!isspace(ch = gc())); *c = '\0';}
void write(const char *c) {while (*c) pc(*(c++));}
str read(str &s) {char ch[100]; read(ch), s = ch; return s;}
void write(const str s) {int len = s.length(); for (int i = 0; i < len; ++i) pc(s[i]);}
template<typename t1>t1 read(t1 &x) {x = 0; bool f = false; char c = gc(); while (!isdigit(c)) f ^= (c == '-'), c = gc(); while (isdigit(c)) x = x * 10 + c - '0', c = gc(); return f ? x = -x : x;}
template<typename t1>void write(t1 x) {x < 0 ? x = -x, pc('-') : 0; short stk[65], top = 0; do stk[++top] = x % 10, x /= 10; while (x > 0); while (top) pc(stk[top--] + '0');}
template<typename t1, typename ...t2>void read(t1 &x, t2 &...y) {read(x), read(y...);}
template<typename t1, typename ...t2>void write(t1 x, t2...y) {write(x), pc(' '), write(y...), pc(' ');}
} using namespace IO;
const int N = 1e6 + 10;
int n, m, root[N], cnt;
int a[N];
struct node {
	int lson, rson, data;
} t[N << 5];
#define mid ((l + r) >> 1)
#define ls t[p].lson
#define rs t[p].rson
int new_node() {
	return ++cnt;
}
int clone(int p) {
	t[new_node()] = t[p];//复制一个新节点
	return cnt;//返回节点编号
}
int build_tree(int l, int r, int *a) {//建树
	int p = new_node();//动态开点
	if (l == r) {
		t[p].data = a[l];
		return p;
	}
	ls = build_tree(l, mid, a);
	rs = build_tree(mid + 1, r, a);
	return p; //返回根节点
}
int modify(int p, int l, int r, int x, int v) {
	p = clone(p);
	if (l == r) {
		t[p].data = v;
		return p;
	}
	if (x <= mid) ls = modify(ls, l, mid, x, v);
	else rs = modify(rs, mid + 1, r, x, v);
	return p;
}
int query(int p, int l, int r, int x) {
	if (l == r) return t[p].data;
	if (x <= mid) return query(ls, l, mid, x);
	else return query(rs, mid + 1, r, x);
}
int main() {
	read(n, m);
	rep(i, 1, n) read(a[i]);
	root[0] = build_tree(1, n, a);
	rep(i, 1, m) {
		int rt, opt, x, v;
		read(rt, opt, x);
		if (opt == 1) {
			read(v);
			root[i] = modify(root[rt], 1, n, x, v);
		}
		else {
			write(query(root[rt], 1, n, x)), pc('\n');
			root[i] = root[rt];
		}
	}
	return 0;
}
