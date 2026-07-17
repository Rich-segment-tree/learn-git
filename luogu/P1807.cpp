//�·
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
bool Null(char &ch) {
	return ch == ' ' || ch == '\n' || ch == '\r' || ch == '\t' || ch == '\0';
}
char Read(char &ch) {
	for (ch = gc(); Null(ch); ch = gc()) {}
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
	} while (!Null(ch) && ch != EOF);
	*s = '\0';
	return len;
}
template<typename Tp> void Write(Tp *s) {
	while (*s) pc(*(s++));
}
str Read(str &s) {
	s.clear();
	char ch;
	for (Read(ch); Null(ch); ch = gc())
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
const int N = 1510, M = 5e4 + 10, INF = INT_MAX;
template<typename Tp, const int num_point, const int num_edge, const int flag>
class ChainForwardStar {
  public:
	struct Edge {
		int v, nxt;//end, the number of the next edge
		Tp w;//weight
	} e[num_edge * flag];
	int head[num_point], idx;
	ChainForwardStar() { Clear(); }
	void Clear() { Mem(head, -1), idx = 0; }
	void AddEdge(int u, int v, Tp w = 1) {
		e[++idx] = {v, head[u], w};
		head[u] = idx;
	}
};
ChainForwardStar<int, N, M, 1> C;
template<typename Tp, const int N>
class Queue {
  private:
	Tp q[N];
	int head;
	int tail;//the position behind the end of queue
  public:
	Queue() { Clear(); }
	void Clear() { head = tail = 0; }
	bool Empty() { return head == tail; }
	bool Enough() { return tail == N; }
	int Size() { return tail - head; }
	Tp operator[](int x) {
		assert(x > 0);
		assert(head + x - 1 < tail);
		return q[head + x - 1];
	}
	Tp Front() {
		assert(!Empty());
		return q[head];
	}
	Tp Back() {
		assert(!Empty());
		return q[tail - 1];
	}
	void Push(Tp x) {
		assert(!Enough());
		q[tail++] = x;
	}
	void Pop() {
		assert(!Empty());
		++head;
		if (Empty()) head = tail = 0;
	}
};
int n, m;
int in[N], dis[N];
int Topo() {
	Queue<int, N> q;
	rep(i, 2, n) {
		dis[i] = -INF;
		if (in[i] == 0) q.Push(i);
	}
	while (!q.Empty()) {
		int u = q.Front();
		q.Pop();
		for (int i = C.head[u]; i != -1; i = C.e[i].nxt) {
			int v = C.e[i].v;
			--in[v];
			if (in[v] == 0) q.Push(v);
		}
	}
	q.Push(1);
	while (!q.Empty()) {
		int u = q.Front();
		q.Pop();
		for (int i = C.head[u]; i != -1; i = C.e[i].nxt) {
			int v = C.e[i].v, w = C.e[i].w;
			if (dis[v] < dis[u] + w)
				dis[v] = dis[u] + w;
			--in[v];
			if (in[v] == 0) q.Push(v);
		}
	}
	if (dis[n] == -INF) return -1;
	return dis[n];
}
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	Read(n, m);
	rep(i, 1, m) {
		int u, v, w;
		Read(u, v, w);
		C.AddEdge(u, v, w);
		++in[v];
	}
	Write(Topo());
	return 0;
}