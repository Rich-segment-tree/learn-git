//[HAOI2007] �����������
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
#define Bin(i) (1 << (i))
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
constexpr int MAXN = 1e3 + 10;
int n, m, k;
int a[MAXN][MAXN];
int Log2[MAXN];
int maxv[MAXN][MAXN][12];
int minv[MAXN][MAXN][12];
template<typename Tp>
Tp max(Tp a, Tp b, Tp c, Tp d) {
	return max(max(a, b), max(c, d));
}
template<typename Tp>
Tp min(Tp a, Tp b, Tp c, Tp d) {
	return min(min(a, b), min(c, d));
}
int ans = INT_MAX;
int query(int x, int y) {
	int s = Log2[k];
	int maxn = max(maxv[x][y][s], maxv[x + k - Bin(s)][y][s], maxv[x][y + k - Bin(s)][s], maxv[x + k - Bin(s)][y + k - Bin(s)][s]);
	int minn = min(minv[x][y][s], minv[x + k - Bin(s)][y][s], minv[x][y + k - Bin(s)][s], minv[x + k - Bin(s)][y + k - Bin(s)][s]);
	return maxn - minn;
}
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	Read(n, m, k);
	Log2[0] = Log2[1] = 0;
	rep(i, 2, 1005) Log2[i] = Log2[i >> 1] + 1;
	rep(i, 1, n)
	rep(j, 1, m) {
		Read(a[i][j]);
		maxv[i][j][0] = a[i][j];
		minv[i][j][0] = a[i][j];
	}
	rep(s, 1, Log2[k]) {
		for (int i = 1; i + Bin(s) - 1 <= n; ++i) {
			for (int j = 1; j + Bin(s) - 1 <= m; ++j) {
				maxv[i][j][s] = max(maxv[i][j][s - 1], maxv[i][j + Bin(s - 1)][s - 1], maxv[i + Bin(s - 1)][j][s - 1], maxv[i + Bin(s - 1)][j + Bin(s - 1)][s - 1]);
				minv[i][j][s] = min(minv[i][j][s - 1], minv[i][j + Bin(s - 1)][s - 1], minv[i + Bin(s - 1)][j][s - 1], minv[i + Bin(s - 1)][j + Bin(s - 1)][s - 1]);
				// cout << "maxv[" << i << "][" << j << "][" << s << "]=" << maxv[i][j][s] << '\n';
				// cout << "minv[" << i << "][" << j << "][" << s << "]=" << minv[i][j][s] << '\n';
			}
		}
	}
	rep(i, 1, n - k + 1) {
		rep(j, 1, m - k + 1) {
			ans = min(ans, query(i, j));
		}
	}
	Write(ans);
	return 0;
}