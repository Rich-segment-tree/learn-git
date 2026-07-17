//[NOI2012] 随机数生成器
#include <bits/stdc++.h>
using std::cin;
using std::cout;
using std::ios;
using ll = long long;
using ull = unsigned long long;
using uint = unsigned int;
using db = double;
using ldb = long double;
using str = std::string;
using pii = std::pair<int, int>;
using pll = std::pair<ll, ll>;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define mp make_pair
#define ft first
#define sd second
#define ppb pop_back
#define ppf pop_front
#define pb push_back
#define pf push_front
#define eb emplace_back
#define ef emplace_front
#define clr clear
#define ins insert
#define ers erase
#define Mem(a, b) memset(a, b, sizeof a)
#define Copy(a, b) memcpy(a, b, sizeof b)
#define Debug(x) std::cerr << #x << '=' << x << ' '
#define File(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)

// #define double ldb
#define il inline
#define tplTp template<typename Tp>
namespace IO {
#ifndef LOCAL
constexpr size_t InSIZE = 1 << 23, OutSIZE = 1 << 23;
class InputClass {
	friend char Read(char &ch);
	friend int Read(char *s);
	friend str Read(str &s);
	tplTp friend Tp Read(Tp &x);
  private:
	char in[InSIZE], *p1 = in, *p2 = in;
	char GetChar() {
		if (p1 == p2) {
			p2 = (p1 = in) + fread(in, 1, InSIZE, stdin);
			if (p1 == p2) return EOF;
		}
		return *p1++;
	}
} InputHelper;
class OutputClass {
	friend void Write(const char &ch);
	tplTp friend void Write(Tp *s);
	friend void Write(const str &s);
	tplTp friend void Write(Tp x);
  public:
	~OutputClass() { Flush(); }
  private:
	char out[OutSIZE], *p = out;
	void PutChar(const char &ch) {
		if (p == out + OutSIZE) Flush();
		*p++ = ch;
	}
	void Flush() {
		if (p == out) return;
		fwrite(out, 1, p - out, stdout);
		p = out;
	}
} OutputHelper;
#define gc() InputHelper.GetChar()
#define pc(x) OutputHelper.PutChar(x)
#else
#define gc() getchar()
#define pc(x) putchar(x)
#endif // LOCAL

il char Read(char &ch) {
	for (ch = gc(); isspace(ch); ch = gc()) {}
	return ch;
}
il void Write(const char &ch) {
	pc(ch);
}
il int Read(char *s) {
	char ch;
	Read(ch);
	int len = 0;
	do {
		*(s++) = ch;
		ch = gc();
		++len;
	} while (ch != EOF && !isspace(ch));
	*s = '\0';
	return len;
}
tplTp il void Write(Tp *s) {
	while (*s) pc(*(s++));
}
il str Read(str &s) {
	s.clear();
	char ch;
	for (Read(ch); !isspace(ch); ch = gc()) s += ch;
	return s;
}
il void Write(const str &s) {
	for (char ch : s) pc(ch);
}
tplTp il Tp Read(Tp &x) {
	x = 0;
	Tp f = 1;
	char ch = gc();
	for (; !isdigit(ch); ch = gc())
		if (ch == '-') f = -1;
	for (; isdigit(ch); ch = gc())
		x = x * 10 + ch - '0';
	return x = x * f;
}
tplTp il void Write(Tp x) {
	if (x < 0) x = -x, pc('-');
	static char stk[42];
	short top = 0;
	do {
		stk[++top] = x % 10 + '0';
		x /= 10;
	} while (x);
	while (top) pc(stk[top --]);
}
template<typename Tp, typename ...Args> il void Read(Tp &x, Args &...y) {
	Read(x), Read(y...);
}
template<typename Tp, typename ...Args> il void Write(Tp x, Args ...y) {
	Write(x), Write(y...);
}

#undef gc
#undef pc
};
#define int ll
#define ll __int128
const int MAXN = 100;
int m, a, c, x0, n, g;
class Matrix { // 矩阵
  public:
	ll a[MAXN][MAXN];
	ll n, m; // 行数, 列数
	Matrix(int n_, int m_): n(n_), m(m_) { Clear(); }
	Matrix(int n_, int m_, const int (&b)[MAXN][MAXN]) : n(n_), m(m_) {
		*this = b;  // 调用赋值运算符
	}
	void Clear() { Mem(a, 0); }
	Matrix &operator = (const int (&b)[MAXN][MAXN]) {
		Clear();
		rep(i, 0, n) rep(j, 0, m) {
			a[i][j] = b[i][j];  // 转换为__int128存储
		}
		return *this;
	}
	Matrix operator + (const Matrix &B) const {
		Matrix res(n, m);
		rep(i, 0, n) rep(j, 0, m)
		res.a[i][j] = a[i][j] + B.a[i][j];
		return res;
	}
	Matrix operator - (const Matrix &B) const {
		Matrix res(n, m);
		rep(i, 0, n) rep(j, 0, m)
		res.a[i][j] = a[i][j] - B.a[i][j];
		return res;
	}
	Matrix operator * (const int k) const {
		Matrix res(n, m);
		rep(i, 0, n) rep(j, 0, m)
		res.a[i][j] = a[i][j] * k;
		return res;
	}
	Matrix operator * (const Matrix &B) const {
		Matrix res(n, B.m);
		rep(i, 0, n) rep(j, 0, B.m)
		rep(k, 0, m)
		(res.a[i][j] += a[i][k] * B.a[k][j] % ::m) %= ::m;
		return res;
	}
	//friend std::istream &operator >> (std::istream &in, Matrix &A) {
	//	rep(i, 0, A.n) rep(j, 0, A.m)
	//	in >> A.a[i][j];
	//	return in;
	//}
	friend std::ostream &operator << (std::ostream &out, const Matrix &A) {
		rep(i, 0, A.n) {
			rep(j, 0, A.m)
			IO::Write(A.a[i][j], ' ');
			IO::Write('\n');
		}
		return out;
	}
};
Matrix Qpow(const Matrix &A, ll b) {
	Matrix res(A.n, A.m);
	rep(i, 0, res.n) res.a[i][i] = 1;
	Matrix k = A;
	for (; b; k = k * k, b >>= 1)
		if (b & 1) res = res * k;
	return res;
}
std::istream &operator >> (std::istream &in, ll &n) {
	str s;
	in >> s;
	n = 0;
	for (char i : s) n = n * 10 + i - '0';
	return in;
}
std::ostream &operator<<(std::ostream &out, ll n) {
	str s;
	while (n) {
		s += ('0' + n % 10);
		n /= 10;
	}
	std::reverse(s.begin(), s.end());
	return out << s;
}
signed main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> m >> a >> c >> x0 >> n >> g;
	int tmp1[MAXN][MAXN] = {
		{0, 0, 0, 0},
		{0, a, 0, 1},
		{0, 1, 0, 0},
		{0, 0, 0, 1}
	};
	int x1 = (a * x0 % m + c) % m;
	Matrix A(3, 3, tmp1);
	int tmp2[MAXN][MAXN] = {
		{0, 0},
		{0, x1},
		{0, x0},
		{0, c}
	};
	Matrix B(3, 1, tmp2);
	A = Qpow(A, n - 1);
	B = A * B;
	cout << B.a[1][1] % g;
	return 0;
}