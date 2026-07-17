//��StOI-1������ѯ��
//#define LOCAL
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using uint = unsigned int;
using db = double;
using ldb = long double;
using str = std::string;
using pii = std::pair<int, int>;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define mp make_pair
#define popb pop_back
#define popf pop_front
#define pushb push_back
#define pushf push_front
#define ft first
#define sd second
#define Mem(a, b) memset(a, b, sizeof a)
#define Debug(x) cerr << #x << '=' << x << ' '
#define File(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
//#define int ll
//#define double ldb
//std::ifstream is(".in", std::ios::in);
//std::ofstream os(".out", std::ios::out);
//#define cin is
//#define cout os
namespace IO {
#ifndef LOCAL
constexpr size_t InSIZE = 1 << 23, OutSIZE = 1 << 23;
class InputClass {
	friend char Read(char &ch);
	friend int Read(char *s);
	friend str Read(str &s);
	template<typename Tp> friend Tp Read(Tp &x);
  private:
	char in[InSIZE], *inptr = in;
	char GetChar() {
		if (inptr == in + InSIZE) {
			size_t len = fread(in, 1, InSIZE, stdin);
			inptr = in;
			if (len == 0) return EOF;
		}
		return *inptr++;
	}
} InputHelper;
class OutputClass {
	friend void Write(const char ch);
	template<typename Tp> friend void Write(Tp *s);
	friend void Write(const str s);
	template<typename Tp> friend void Write(Tp x);
  public:
	~OutputClass() { Flush(); }
  private:
	char out[OutSIZE], *outptr = out;
	void PutChar(const char ch) {
		if (outptr == out + OutSIZE) Flush();
		*outptr++ = ch;
	}
	void Flush() {
		fwrite(out, 1, outptr - out, stdout);
		outptr = out;
	}
} OutputHelper;
#define gc() InputHelper.GetChar()
#define pc(x) OutputHelper.PutChar(x)
#else
#define gc() getchar()
#define pc(x) putchar(x)
#endif
bool Empty(char &ch) {
	return ch == ' ' || ch == '\n' || ch == '\r' || ch == '\t' || ch == '\0';
}
char Read(char &ch) {
	for (ch = gc(); Empty(ch); ch = gc()) {}
	return ch;
}
void Write(const char ch) {
	pc(ch);
}
int Read(char *s) {
	char ch;
	Read(ch);
	int len = 0;
	do {
		*(s++) = ch;
		ch = gc();
		++len;
	} while (!Empty(ch) && ch != EOF);
	*s = '\0';
	return len;
}
template<typename Tp> void Write(Tp *s) {
	while (*s) pc(*(s++));
}
str Read(str &s) {
	s.clear();
	char ch;
	for (Read(ch); Empty(ch); ch = gc())
		s += ch;
	return s;
}
void Write(const str s) {
	for (char ch : s) pc(ch);
}
template<typename Tp> Tp Read(Tp &x) {
	x = 0;
	Tp f = 1;
	char ch = gc();
	for (; ch < '0' || '9' < ch; ch = gc())
		if (ch == '-') f = -1;
	for (; '0' <= ch && ch <= '9'; ch = gc())
		x = x * 10 + ch - '0';
	return x = x * f;
}
template<typename Tp> void Write(Tp x) {
	if (x < 0) x = -x, pc('-');
	char stk[25];
	short top = 0;
	do {
		stk[++top] = x % 10 + '0';
		x /= 10;
	} while (x);
	while (top) pc(stk[top--]);
}
template<typename Tp, typename ...Args> void Read(Tp &x, Args &...y) {
	Read(x), Read(y...);
}
template<typename Tp, typename ...Args> void Write(Tp x, Args ...y) {
	Write(x), Write(y...);
}
#undef gc
#undef pc
} using namespace IO;
const int N = 5e5 + 10;
template<typename Tp, const int num_point, const int num_edge, const int flag>
class ChainForwardStar {
  public:
	struct Edge {
		int v, nxt;
		Tp w;
	} e[num_edge * flag];
	int head[num_point], idx;
	ChainForwardStar() { Clear(); }
	void Clear() { Mem(head, -1), idx = 0; }
	void AddEdge(int u, int v, Tp w = 1) {
		e[++idx] = {v, head[u], w};
		head[u] = idx;
	}
};
ChainForwardStar<int, N, N, 2> C;
int depth[N], fa[N][22], Size[N];
void Dfs(int u, int f) {
	depth[u] = depth[f] + 1;
	fa[u][0] = f;
	rep(i, 1, 20) fa[u][i] = fa[fa[u][i - 1]][i - 1];
	Size[u] = 1;
	for (int i = C.head[u]; i != -1; i = C.e[i].nxt) {
		int v = C.e[i].v;
		if (v == f) continue;
		Dfs(v, u);
		Size[u] += Size[v];
	}
}
int Lca(int x, int y) {
	if (x == y) return x;
	if (depth[x] < depth[y]) swap(x, y);
	pre(s, 20, 0)
	if (depth[fa[x][s]] >= depth[y])
		x = fa[x][s];
	if (x == y) return x;
	pre(s, 20, 0)
	if (fa[x][s] != fa[y][s])
		x = fa[x][s], y = fa[y][s];
	return fa[x][0];
}
bool check(int x, int y, int z) {//z �Ƿ��� x �� y ��·����
	return depth[Lca(x, z)] + depth[Lca(y, z)] - depth[z] == depth[Lca(x, y)];
}
int get(int x, int lca) {
	if (x == lca) return 0;
	pre(s, 20, 0)
	if (depth[fa[x][s]] > depth[lca])
		x = fa[x][s];
	return x;
}
int n, q;
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	Read(n, q);
	rep(i, 1, n - 1) {
		int x, y;
		Read(x, y);
		C.AddEdge(x, y);
		C.AddEdge(y, x);
	}
	Dfs(1, 0);
	while (q--) {
		int a, b, c;
		Read(a, b, c);
		int d = Lca(a, b);
		if (d == c) Write(n - Size[get(a, d)] - Size[get(b, d)], '\n');
		else if (check(a, d, c)) Write(Size[c] - Size[get(a, c)], '\n');
		else if (check(b, d, c)) Write(Size[c] - Size[get(b, c)], '\n');
		else Write("0\n");
	}
	return 0;
}