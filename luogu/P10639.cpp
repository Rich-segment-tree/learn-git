//BZOJ4695 最佳女选手
//#define LOCAL
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using uint = unsigned int;
using db = double;
using ldb = long double;
using str = std::string;
using lll = __int128;
using pii = std::pair<int, int>;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define il inline
#define mp make_pair
#define popb pop_back
#define popf pop_front
#define pushb push_back
#define pushf push_front
#define ft first
#define sd second
#define mem(a, b) memset(a, b, sizeof a)
#define debug(x) cerr << #x << '=' << x << ' '
#define FILE(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
#define int ll
//#define double ldb
//ifstream is(".in",ios::in);
//ofstream os(".out",ios::out);
//#define cin is
//#define cout os
namespace IO {
#ifndef LOCAL
constexpr size_t SIZE = 1 << 20;
char in[SIZE], *inptr = in, out[SIZE], *outptr = out;
il char get_char() {
	if (inptr == in + SIZE) {
		size_t len = fread(in, 1, SIZE, stdin);
		inptr = in;
		if (len == 0) return EOF;
	}
	return *inptr++;
}
il void flush() {
	fwrite(out, 1, outptr - out, stdout);
	outptr = out;
}
il void put_char(const char ch) {
	if (outptr == out + SIZE)
		flush();
	*outptr++ = ch;
}
class Flush {
  public:
	il ~Flush() {
		flush();
	}
} _;
#define gc() get_char()
#define pc(x) put_char(x)
#else
#define gc() getchar()
#define pc(x) putchar(x)
#endif
il char read(char &ch) {
	for (ch = gc(); ch == ' ' || ch == '\n' || ch == '\r' || ch == '\t' || ch == '\0'; ch = gc()) {}
	return ch;
}
il void write(const char ch) {
	pc(ch);
}
il int read(char *c) {
	char ch;
	read(ch);
	int len = 0;
	do
		*(c++) = ch, ch = gc(), ++len;
	while (ch != ' ' && ch != '\n' && ch != '\r' && ch != '\t' && ch != '\0' && ch != EOF);
	*c = '\0';
	return len;
}
template<typename T> il void write(T *c) {
	while (*c) pc(*(c++));
}
il str read(str &s) {
	s.clear();
	char ch;
	for (read(ch); ch != ' ' && ch != '\n' && ch != '\r' && ch != '\t' && ch != '\0'; ch = gc())
		s += ch;
	return s;
}
il void write(const str s) {
	for (char ch : s) pc(ch);
}
template<typename T> il T read(T &x) {
	x = 0;
	T f = 1;
	char ch = gc();
	for (; ch < '0' || '9' < ch; ch = gc())
		if (ch == '-') f = -1;
	for (; '0' <= ch && ch <= '9'; ch = gc())
		x = x * 10 + ch - '0';
	if (ch == '.') {
		long double tmp = 1.0;
		for (ch = gc(); '0' <= ch && ch <= '9'; ch = gc())
			tmp /= 10.0, x += tmp * (ch - '0');
	}
	return x = x * f;
}
template<typename T> il void write(T x) {
	if (x < 0) x = -x, pc('-');
	char stk[25];
	short top = 0;
	do
		stk[++top] = x % 10 + '0', x /= 10;
	while (x);
	while (top)
		pc(stk[top--]);
}
template < typename T, typename = typename std::enable_if < std::is_same<db, T>::value || std::is_same<ldb, T>::value >::type >
il void write(T x, int num = 6) {
	if (num == 0) {
		write(ll(round(x)));
		return;
	}
	write(ll(x));
	x -= ll(x);
	if (x < 0) x = -x;
	pc('.');
	ll tmp = 1;
	rep(i, 1, num) x *= 10, tmp *= 10;
	x = round(x);
	rep(i, 1, num) {
		tmp /= 10;
		pc(ll(x) / tmp % 10 + '0');
	}
}
template<typename T, typename ...Args> il void read(T &x, Args &...y) {
	read(x), read(y...);
}
template<typename T, typename ...Args> il void write(T x, Args ...y) {
	write(x), write(y...);
}
} using namespace IO;
const int N = 5e5 + 10, INF = INT_MAX;
int n, a[N], m;
template<typename T, const int N>
class segment_tree {
  private:
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
	struct node {
		T sum, max, min, max2, min2;//严格次大次小值
		int maxcnt, mincnt;//最大最小值的出现次数
		T addtag, maxtag, mintag;
		il node operator + (const node &b) const {
			node res;
			res.addtag = 0;
			res.maxtag = -INF;
			res.mintag = INF;
			res.sum = sum + b.sum;
			res.max = std::max(max, b.max);
			res.min = std::min(min, b.min);
			if (max == b.max) {
				res.maxcnt = maxcnt + b.maxcnt;
				res.max2 = std::max(max2, b.max2);
			}
			if (max > b.max) {
				res.maxcnt = maxcnt;
				res.max2 = std::max(max2, b.max);
			}
			if (max < b.max) {
				res.maxcnt = b.maxcnt;
				res.max2 = std::max(max, b.max2);
			}
			if (min == b.min) {
				res.mincnt = mincnt + b.mincnt;
				res.min2 = std::min(min2, b.min2);
			}
			if (min > b.min) {
				res.mincnt = b.mincnt;
				res.min2 = std::min(min, b.min2);
			}
			if (min < b.min) {
				res.mincnt = mincnt;
				res.min2 = std::min(min2, b.min);
			}
			return res;
		}
	} t[N << 2];
  public:
	il void build_tree(const int p, const int l, const int r, const T *a) {//建树
		t[p].mintag = INF;
		t[p].maxtag = -INF;
		if (l == r) {
			t[p].sum = t[p].max = t[p].min = a[l];
			t[p].min2 = INF;
			t[p].max2 = -INF;
			t[p].maxcnt = t[p].mincnt = 1;
			return;
		}
		build_tree(ls, l, mid, a);
		build_tree(rs, mid + 1, r, a);
		t[p] = t[ls] + t[rs];
	}
	il void modify_add(const int p, const int l, const int r, const int x, const int y, const T v) {//区间加
		if (x <= l && r <= y) {
			Apply_add(p, l, r, v);
			return;
		}
		Push_down(p, l, r);
		if (x <= mid) modify_add(ls, l, mid, x, y, v);
		if (y > mid) modify_add(rs, mid + 1, r, x, y, v);
		t[p] = t[ls] + t[rs];
	}
	il void modify_max(const int p, const int l, const int r, const int x, const int y, const T v) {//区间小于 v 的数赋值成 v
		if (t[p].min >= v) return;
		if (x <= l && r <= y && t[p].min2 > v) {
			Apply_max(p, v);//对于次小值比 v 大的，把最小值修改了
			return;
		}
		Push_down(p, l, r);
		if (x <= mid) modify_max(ls, l, mid, x, y, v);
		if (y > mid) modify_max(rs, mid + 1, r, x, y, v);
		t[p] = t[ls] + t[rs];
	}
	il void modify_min(const int p, const int l, const int r, const int x, const int y, const T v) {//区间大于 v 的数赋值成 v
		if (t[p].max <= v) return;
		if (x <= l && r <= y && t[p].max2 < v) { //对于次大值比 v 小的，把最大值修改了
			Apply_min(p, v);
			return;
		}
		Push_down(p, l, r);
		if (x <= mid) modify_min(ls, l, mid, x, y, v);
		if (y > mid) modify_min(rs, mid + 1, r, x, y, v);
		t[p] = t[ls] + t[rs];
	}
	node query(const int p, const int l, const int r, const int x, const int y) {
		if (x <= l && r <= y) return t[p];
		Push_down(p, l, r);
		if (y <= mid) return query(ls, l, mid, x, y);
		if (x > mid) return query(rs, mid + 1, r, x, y);
		return query(ls, l, mid, x, y) + query(rs, mid + 1, r, x, y);
	}
  private:
	il void Apply_add(const int p, const int l, const int r, const T v) {
		t[p].sum += (r - l + 1) * v;
		t[p].addtag += v;
		t[p].max += v;
		t[p].min += v;
		if (t[p].min2 != INF) t[p].min2 += v;
		if (t[p].max2 != -INF) t[p].max2 += v;
		if (t[p].mintag != INF) t[p].mintag += v;
		if (t[p].maxtag != -INF) t[p].maxtag += v;
	}
	il void Apply_max(const int p, const T v) {
		if (t[p].min > v) return; //如果整个区间都比 v 大，就不去修改了
		t[p].sum += (v - t[p].min) * t[p].mincnt;
		if (t[p].max == t[p].min) t[p].max = v;
		if (t[p].max2 == t[p].min) t[p].max2 = v;
		if (t[p].mintag < v) t[p].mintag = v;
		t[p].min = v;
		t[p].maxtag = v;
	}
	il void Apply_min(const int p, const T v) {
		if (t[p].max <= v) return; //如果整个区间都比 v 小，就不去修改了
		t[p].sum += (v - t[p].max) * t[p].maxcnt;
		if (t[p].min == t[p].max) t[p].min = v;
		if (t[p].min2 == t[p].max) t[p].min2 = v;
		if (t[p].maxtag > v) t[p].maxtag = v;
		t[p].max = v;
		t[p].mintag = v;
	}
	il void Push_down(const int p, const int l, const int r) {
		if (t[p].addtag) {
			Apply_add(ls, l, mid, t[p].addtag);
			Apply_add(rs, mid + 1, r, t[p].addtag);
			t[p].addtag = 0;
		}
		if (t[p].maxtag != -INF) {
			Apply_max(ls, t[p].maxtag);
			Apply_max(rs, t[p].maxtag);
			t[p].maxtag = -INF;
		}
		if (t[p].mintag != INF) {
			Apply_min(ls, t[p].mintag);
			Apply_min(rs, t[p].mintag);
			t[p].mintag = INF;
		}
	}
#undef mid
#undef ls
#undef rs
};
segment_tree<ll, N> T;
signed main() {
	read(n);
	rep(i, 1, n) read(a[i]);
	T.build_tree(1, 1, n, a);
	read(m);
	while (m--) {
		int opt, l, r, x;
		read(opt, l, r);
		if (opt == 1) read(x), T.modify_add(1, 1, n, l, r, x);
		if (opt == 2) read(x), T.modify_max(1, 1, n, l, r, x);
		if (opt == 3) read(x), T.modify_min(1, 1, n, l, r, x);
		if (opt == 4) write(T.query(1, 1, n, l, r).sum, '\n');
		if (opt == 5) write(T.query(1, 1, n, l, r).max, '\n');
		if (opt == 6) write(T.query(1, 1, n, l, r).min, '\n');
	}
	return 0;
}
