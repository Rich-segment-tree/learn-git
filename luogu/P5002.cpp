//专心OI - 找祖�?
#define LOCAL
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
#define int ll
//#define double ldb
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
const int N = 1e4 + 10;
template<typename Tp, const int num_point, const int num_edge, const int flag>
class ChainForwardStar {
  public:
	struct Node {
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
int son[N], ans[N];
void Dfs(int u, int f) {
	for (int i = C.head[u]; i != -1; i = C.e[i].nxt) {
		int v = C.e[i].v;
		if (v == f) continue;
		Dfs(v, u);
		ans[u] += son[u] * son[v];
		son[u] += son[v];
	}
	ans[u] += son[u];
	ans[u] *= 2;
	++son[u];
	++ans[u];
}
int n, root, m;
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	Read(n, root, m);
	// rep(i, 1, n) ans[i] = 1;
	rep(i, 1, n - 1) {
		int a, b;
		Read(a, b);
		C.AddEdge(a, b);
		C.AddEdge(b, a);
	}
	Dfs(root, 0);
	while (m--) {
		int p;
		Read(p);
		Write(ans[p], '\n');
	}
	return 0;
}
