//��ģ�塿����
#define LOCAL
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef double db;
typedef long double ldb;
typedef string str;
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
il void write(const string s) {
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
template<typename T> il void write(T x, int num) {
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
const int N = 1e4 + 10, M = 1e5 + 10;
template<typename T, const int N, const int M, const int flag> class chain_forward_star {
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
	il void add_edge(const int u, const int v, const T w = 1) {
		e[++idx] = {v, head[u], w};
		head[u] = idx;
	}
};
chain_forward_star<int, N, M, 1> c, c1;
int n, m, ans;
int w[N];
stack<int> stk;
bool instk[N];
int dfn[N], low[N], timestamp;
int belong[N], Size[N], cnt, ww[N];
int in[N], dis[N];
il void tarjan(int u) {
	dfn[u] = low[u] = ++timestamp;
	stk.push(u);
	instk[u] = true;
	for (re int i = c.head[u]; i != -1; i = c.e[i].nxt) {
		int v = c.e[i].v;
		if (dfn[v] == 0) {
			tarjan(v);
			low[u] = min(low[u], low[v]);
		}
		else if (instk[v])
			low[u] = min(low[u], low[v]);
	}
	if (dfn[u] == low[u]) {
		++cnt;
		while (stk.top() != u) {
			belong[stk.top()] = cnt;
			++Size[cnt];
			ww[cnt] += w[stk.top()];
			instk[stk.top()] = false;
			stk.pop();
		}
		belong[stk.top()] = cnt;
		++Size[cnt];
		ww[cnt] += w[stk.top()];
		instk[stk.top()] = false;
		stk.pop();
	}
}
il void topoans) {
	queue<int> q;
	for (int i = 1; i <= cnt; ++i)
		if (in[i] == 0)
			q.push(i), dis[i] = ww[i];
	while (!q.empty()) {
		ans
		ansnt u = q.front();
		q.pop();
		for (re int i = c1.head[u]; i != -1; i = c1.e[i].nxt) {
			int v = c1.e[i].v;
			dis[v] = max(dis[v], dis[u] + ww[v]);
			--in[v]; ans
			if (in[v] == 0) q.push(v);
		}
	}
	rep(i, 1, cnt)
	ans = max(ans, dis[i]);
}
int main() {
	read(n, m);
	rep(i, 1, n) read(w[i]);
	rep(i, 1, m) {
		int u, v;
		read(u, v);
		c.add_edge(u, v);
	}
	rep(i, 1, n)
	if (dfn[i] == 0)
		tarjan(i);
	rep(u, 1, n) {
		for (re int i = c.head[u]; i != -1; i = c.e[i].nxt) {
			int v = c.e[i].v;
			if (belong[u] != belong[v]) {
				c1.add_edge(belong[u], belong[v]);
				++in[belong[v]];
			}
		}
	}
	topo();
	write(ans);
	return 0;
}
