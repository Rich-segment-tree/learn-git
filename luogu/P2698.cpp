//[USACO12MAR] Flowerpot S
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
const int N = 1e5 + 10;
int n, d;
struct Water {
	int x, y;
	bool operator < (const Water &b) const {
		if (x == b.x) return y < b.y;
		return x < b.x;
	}
} wa[N];
deque<int> demin, demax;
bool check(int w) {
	demax.clear();
	demin.clear();
	rep(i, 1, n) {
		while (!demax.empty() && wa[demax.front()].x < wa[i].x - w)
			demax.popf();
		while (!demax.empty() && wa[demax.back()].y <= wa[i].y)
			demax.popb();
		while (!demin.empty() && wa[demin.front()].x < wa[i].x - w)
			demin.popf();
		while (!demin.empty() && wa[demin.back()].y >= wa[i].y)
			demin.popb();
		demax.pushb(i), demin.pushb(i);
		if (!demax.empty() && !demin.empty() && wa[demax.front()].y - wa[demin.front()].y >= d)
			return true;
	}
	return false;
}
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	Read(n, d);
	rep(i, 1, n) Read(wa[i].x, wa[i].y);
	sort(wa + 1, wa + n + 1);
	int l = 1, r = 1e6 + 1;
	if (!check(r)) {
		Write(-1);
		return 0;
	}
	while (l < r) {
		int mid = ((l + r) >> 1);
		if (check(mid)) r = mid;
		else l = mid + 1;
	}
	Write(r);
	return 0;
}