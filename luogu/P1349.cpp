//广义斐波那契数列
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

#define N 5
ll n, MOD;
ll a1, a2, p, q;
struct Matrix {
	ll a[N][N];
	ll n, m; //行数，列数
	il void re() {
		for (int i = 1; i <= n; i++)
			for (int j = 1; j <= m; j++)
				scanf("%lld", &a[i][j]);
		return;
	}
	il void write() {
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= m; j++)
				printf("%lld ", a[i][j]);
			printf("\n");
		}
		return;
	}
} A, B, C, D;
il Matrix operator * (const Matrix &A, const Matrix &B) {
	Matrix res;
	int n = A.n, m = A.m, p = B.m;
	for (int i = 1; i <= n; i++)
		for (int j = 1; j <= p; j++) {
			res.a[i][j] = 0;
			for (int k = 1; k <= m; k++) {
				res.a[i][j] += A.a[i][k] * B.a[k][j];
				res.a[i][j] %= MOD;
			}
		}
	res.n = n, res.m = p;
	return res;
}
il Matrix qpow(Matrix &A, int b) {
	Matrix res = A, k = A;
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
	cin >> p >> q >> a1 >> a2 >> n >> MOD;
	if (n < 3) {
		if (n == 1)cout << a1;
		else cout << a2;
		return 0;
	}
	A.a[1][1] = p; A.a[1][2] = q;
	A.a[2][1] = 1; A.a[2][2] = 0;
	A.m = A.n = 2;
	B = qpow(A, n - 2);
	C.a[1][1] = a2;
	C.a[2][1] = a1;
	C.n = 2, C.m = 1;
	D = B * C;
	cout << D.a[1][1];
	return 0;
}


