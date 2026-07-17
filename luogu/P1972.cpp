//[SDOI2009] HH的项链
#include <bits/stdc++.h>
//#define LOCAL
using namespace std;
typedef long long ll;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
//#define int ll
namespace IO {
#ifndef LOCAL
constexpr int Z = 1 << 26;
char buf[Z], *p1 = buf, *p2 = buf, obuf[Z], *p3 = obuf;
#define gc() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, Z, stdin), p1 == p2) ? EOF : *p1++)
#define flush() (fwrite(obuf, p3 - obuf, 1, stdout))
#define pc(x) ((p3 - obuf < Z) ? (*p3++ = x) : (flush(), p3 = obuf , *p3++ = x))
class Flush {public: ~Flush() {flush();}} _;
#else
#define gc() getchar()
#define pc(x) putchar(x)
#endif
template<typename t1>t1 read(t1 &x) {x = 0; bool f = false; char c = gc(); while (!isdigit(c)) f ^= (c == '-'), c = gc(); while (isdigit(c)) x = x * 10 + c - '0', c = gc(); return f ? x = -x : x;}
template<typename t1>void write(t1 x) {x < 0 ? x = -x, pc('-') : 0; short stk[65], top = 0; do stk[++top] = x % 10, x /= 10; while (x > 0); while (top) pc(stk[top--] + '0');}
template<typename t1, typename ...t2>void read(t1 &x, t2 &...y) {read(x), read(y...);}
template<typename t1, typename ...t2>void write(t1 x, t2...y) {write(x), pc(' '), write(y...), pc(' ');}
} using namespace IO;
const int N = 1e6 + 10;
#define lowbit(x) ((x) & (-(x)))
struct seg {
	int l, r, id;
	bool operator < (const seg &b) const {
		return r < b.r;
	}
} ask[N];
int n, m, a[N];
int booll[N], ans[N];
class binary_index_tree {//树状数组
  private:
	int t[N];
  public:
	binary_index_tree() {clear();}
	void clear() {memset(t, 0, sizeof t);}
	void add(int x, const int v) {//将x的位置加上v
		while (x <= n)
			t[x] += v, x += lowbit(x);
	}
	int sum(int x) const {//1 ~ x的和
		int res = 0;
		while (x != 0)
			res += t[x], x -= lowbit(x);
		return res;
	}
	int query(const int l, const int r) const {//查询l ~ r区间和
		return sum(r) - sum(l - 1);
	}
};
binary_index_tree T;
int main() {
	read(n);
	rep(i, 1, n) read(a[i]);
	read(m);
	rep(i, 1, m) {
		read(ask[i].l, ask[i].r);
		ask[i].id = i;
	}
	sort(ask + 1, ask + 1 + m);
	int next = 1;
	rep(i, 1, m) {
		rep(j, next, ask[i].r) {
			if (booll[a[j]])
				T.add(booll[a[j]], -1);
			T.add(j, 1);
			booll[a[j]] = j;
		}
		next = ask[i].r + 1;
		ans[ask[i].id] = T.query(ask[i].l, ask[i].r);
	}
	rep(i, 1, m)
	write(ans[i]), pc('\n');
	return 0;
}
