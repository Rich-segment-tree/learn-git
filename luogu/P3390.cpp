//矩阵 A×B
#define LOCAL
#include <bits/stdc++.h>
using namespace std;
#define il inline
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef string str;
#define mem(a,b) memset(a,b,sizeof(a))
#define rep(i,x,y) for(int i=(x);i<=(y);i++)
#define pre(i,x,y) for(int i=(x);i>=(y);i--)
#define debug(x) cerr<<#x<<'='<<x<<' '
#define sc scanf
#define pr printf

//ifstream is(".in",ios::in);
//ofstream os(".out",ios::out);
//#define cin is
//#define cout os
namespace IO {
#ifndef LOCAL
const int Z = 1 << 20;
char buf[Z], *p1 = buf, *p2 = buf, obuf[Z], *p3 = obuf;
#define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,Z,stdin),p1==p2)?EOF:*p1++)
#define flush() (fwrite(obuf,p3-obuf,1,stdout))
#define pc(x) ((p3-obuf<Z)?(*p3++=x):(flush(),p3=obuf,*p3++=x))
class Flush {public: ~Flush() {flush();}} _;
#else
#define gc() getchar()
#define pc(x) putchar(x)
#endif
il char re(char &c) {do c = gc(); while (isspace(c)); return c;}
il void write(const char c) {pc(c); return;}
il void re(char *c) {char ch; re(ch); do *(c++) = ch; while (!isspace(ch = gc()) && ~ch); return;}
il void write(const char *c) {while (*c)pc(*(c++)); return;}
il str re(str &s) {char ch[100]; re(ch), s = ch; return s;}
il void write(const str s) {int len = s.length(); for (int i = 0; i < len; i++)pc(s[i]); return;}
template<typename t1>il t1 re(t1 &x) {x = 0; bool f(0); char c = gc(); while (!isdigit(c))f ^= (c == '-'), c = gc(); while (isdigit(c))x = (x << 1) + (x << 3) + c - 48, c = gc(); return f ? x = (~x + 1) : x;}
template<typename t1>il void write(t1 x) {x < 0 ? x = -x, pc('-') : 0; short Stack[65], top(0); do Stack[++top] = x % 10, x /= 10; while (x); while (top) pc(Stack[top--] + '0'); return;}
template<typename t1, typename ...t2>il void re(t1 &x, t2&...y) {re(x), re(y...); return;}
template<typename t1, typename ...t2>il void write(t1 x, t2...y) {write(x), pc(' '), write(y...), pc(' '), sizeof...(y) ^ 1 ? 0 : pc('\n'); return;}
} using namespace IO;

#define N 110
ll n, k;
struct Matrix {
	ll a[N][N];
	ll n, m; //行数，列数
	il void re() {
		for (int i = 1; i <= n; i++)
			for (int j = 1; j <= m; j++)
				cin >> a[i][j];
		return;
	}
	il void write() {
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= m; j++)
				cout << a[i][j] << ' ';
			cout << '\n';
		}
		return;
	}
} A;
il Matrix operator + (const Matrix &A, const Matrix &B) {
	Matrix res;
	int n = A.n, m = A.m;
	for (int i = 1; i <= n; i++)
		for (int j = 1; j <= m; j++)
			res.a[i][j] = A.a[i][j] + B.a[i][j];
	res.n = n, res.m = m;
	return res;
}
il Matrix operator - (const Matrix &A, const Matrix &B) {
	Matrix res;
	int n = A.n, m = A.m;
	for (int i = 1; i <= n; i++)
		for (int j = 1; j <= m; j++)
			res.a[i][j] = A.a[i][j] - B.a[i][j];
	res.n = n, res.m = m;
	return res;
}
il Matrix operator * (const ll &k, const Matrix &A) {
	Matrix res;
	int n = A.n, m = A.m;
	for (int i = 1; i <= n; i++)
		for (int j = 1; j <= m; j++)
			res.a[i][j] = A.a[i][j] * k;
	res.n = n, res.m = m;
	return res;
}
il Matrix operator * (const Matrix &A, const Matrix &B) {
	Matrix res;
	int n = A.n, m = A.m, p = B.m;
	for (int i = 1; i <= n; i++)
		for (int j = 1; j <= p; j++) {
			res.a[i][j] = 0;
			for (int k = 1; k <= m; k++) {
				res.a[i][j] += A.a[i][k] * B.a[k][j];
				res.a[i][j] %= 1000000007;
			}
		}
	res.n = n, res.m = p;
	return res;
}
il Matrix qpow(Matrix &A, ll b) {
	Matrix res = A, k = A;
	if (b == 0) {
		rep(i, 1, n) {
			rep(j, 1, n) {
				res.a[i][j] = (i == j);
			}
		}
		res.n = res.m = n;
		return res;
	}
	b--;
	while (b) {
		if (b & 1)
			res = res * k;
		k = k * k;
		b >>= 1;
	}
	return res;
}
int main() {
	cin >> n >> k;
	A.n = A.m = n;
	A.re();
	Matrix B = qpow(A, k);
	B.write();
	return 0;
}
