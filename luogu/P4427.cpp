//���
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
constexpr size_t kSIZE = 1 << 20;
class IOClass {
	friend char Read(char &ch);
	friend void Write(const char ch);
	friend int Read(char *s);
	template<typename Tp> friend void Write(Tp *s);
	friend str Read(str &s);
	friend void Write(const str s);
	template<typename Tp> friend Tp Read(Tp &x);
	template<typename Tp> friend void Write(Tp x);
  public:
	~IOClass() { Flush(); }
  private:
	char in[kSIZE], *inptr = in, out[kSIZE], *outptr = out;
	char GetChar() {
		if (inptr == in + kSIZE) {
			size_t len = fread(in, 1, kSIZE, stdin);
			inptr = in;
			if (len == 0) return EOF;
		}
		return *inptr++;
	}
	void PutChar(const char ch) {
		if (outptr == out + kSIZE) Flush();
		*outptr++ = ch;
	}
	void Flush() {
		fwrite(out, 1, outptr - out, stdout);
		outptr = out;
	}
} IOHelper;
#define gc() IOHelper.GetChar()
#define pc(x) IOHelper.PutChar(x)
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
const int MAXN = 3e5 + 10, MAXK = 50 + 10;
const ll p = 998244353;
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
ChainForwardStar<int, MAXN, MAXN, 2> C;
int dep[MAXN];
ll pre[MAXN][MAXK];
int fa[MAXN][21];
ll Qpow(ll a, ll b) {
	ll res = 1;
	while (b) {
		if (b & 1)
			res = res * a % p;
		a = a * a % p;
		b >>= 1;
	}
	return res;
}
void Dfs(int u, int f) {
	dep[u] = dep[f] + 1;
	fa[u][0] = f;
	rep(i, 1, 50)
	pre[u][i] = (pre[f][i] + Qpow(dep[u], i) + p) % p;
	rep(i, 1, 20)
	fa[u][i] = fa[fa[u][i - 1]][i - 1];
	for (int i = C.head[u]; i != -1; i = C.e[i].nxt) {
		int v = C.e[i].v;
		if (v == f) continue;
		Dfs(v, u);
	}
}
int Lca(int x, int y) {
	if (x == y) return x;
	if (dep[x] < dep[y]) swap(x, y);
	pre(s, 20, 0)
	if (dep[fa[x][s]] >= dep[y])
		x = fa[x][s];
	if (x == y) return x;
	pre(s, 20, 0)
	if (fa[x][s] != fa[y][s])
		x = fa[x][s], y = fa[y][s];
	return fa[x][0];
}
int n, m;
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	Read(n);
	rep(i, 1, n - 1) {
		int u, v;
		Read(u, v);
		C.AddEdge(u, v);
		C.AddEdge(v, u);
	}
	dep[1] = -1;
	Dfs(1, 1);
	Read(m);
	while (m--) {
		int a, b, k;
		Read(a, b, k);
		int t = Lca(a, b);
		ll res1 = (pre[a][k] + pre[b][k] + p) % p;
		ll res2 = (pre[t][k] + pre[fa[t][0]][k] + p) % p;
		Write((res1 - res2 + p) % p, '\n');
	}
	return 0;
}