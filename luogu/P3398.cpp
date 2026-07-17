//≤÷ Û’“ sugar
//#define LOCAL
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef double db;
typedef long double ldb;
typedef string str;
typedef __int128 lll;
typedef __uint128_t ulll;
#define rep(i, a, b) for(re int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(re int i = (a); i >= (b); --i)
#define il inline
#define re register
#define mp make_pair
#define popb pop_back
#define popf pop_front
#define pushb push_back
#define pushf push_front
#define fir first
#define sec second
#define mem(a,b) memset(a, b, sizeof a)
#define debug(x) cerr << #x << '=' << x << ' '
//#define int ll
//#define double ldb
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
template<typename T, typename ...Args> il void read(T &x, Args &...y) {
	read(x), read(y...);
}
template<typename T, typename ...Args> il void write(T x, Args ...y) {
	write(x), write(y...);
}
} using namespace IO;
const int N = 1e5 + 10, M = N;
int n, q;
template<typename T, const int N, const int M, const int flag>
class chain_forward_star {
  public:
	struct edge {
		int v, nxt;
		T w;
	} e[M * flag];
	int head[N], idx;
	chain_forward_star() {
		clear();
	}
	il void clear() {
		mem(head, -1), idx = 0;
	}
	il void add_edge(const int u, const int v, const T w = 1) {//º”±ﬂ
		e[++idx] = {v, head[u], w};
		head[u] = idx;
	}
};
chain_forward_star<int, N, M, 2> c;
int depth[N], Log2[N], fa[N][18];
il void init() {
	Log2[0] = Log2[1] = 0;
	rep(i, 1, N - 1) Log2[i] = Log2[i >> 1] + 1;
}
il void dfs(int now, int f) {
	depth[now] = depth[f] + 1;
	fa[now][0] = f;
	rep(i, 1, 17)
	fa[now][i] = fa[fa[now][i - 1]][i - 1];
	for (re int i = c.head[now]; i != -1; i = c.e[i].nxt) {
		int v = c.e[i].v;
		if (v == f) continue;
		dfs(v, now);
	}
}
il int lca(int x, int y) {
	if (x == y) return x;
	if (depth[x] < depth[y]) swap(x, y);
	for (re int s = Log2[depth[x] - depth[y]]; s >= 0; --s)
		if (depth[fa[x][s]] >= depth[y])
			x = fa[x][s];
	if (x == y) return x;
	for (re int s = Log2[depth[x]]; s >= 0; --s)
		if (fa[x][s] != fa[y][s])
			x = fa[x][s], y = fa[y][s];
	return fa[x][0];
}
il int query(int x, int y) {
	return depth[x] + depth[y] - (depth[lca(x, y)] << 1);
}
int main() {
	init();
	read(n, q);
	rep(i, 1, n - 1) {
		int u, v;
		read(u, v);
		c.add_edge(u, v);
		c.add_edge(v, u);
	}
	dfs(1, 0);
	while (q--) {
		int a, b, c, d;
		read(a, b, c, d);
		if (query(a, b) + query(c, d) >= query(a, c) + query(b, d))
			write("Y\n");
		else write("N\n");
	}
	return 0;
}
