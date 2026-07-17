//刷题比赛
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

//ifstream is("D.in",ios::in);
//ofstream os("D.out",ios::out);
//#define cin is
//#define cout os

#define N 20
ll n, MOD, p, q, r, t, u, v, w, x, y, z;
struct Matrix {
	ll a[N][N];
	ll n, m; //行数，列数
	il void write() {
		rep(i, 1, n) {
			rep(j, 1, m)
			cout << a[i][j] << ' ';
			cout << '\n';
		}
	}
} A, B, C, D;
il ll mul(ll a, ll b) {
	ll res = 0;
	while (b) {
		if (b & 1)
			res += a, res %= MOD;
		a = (a << 1);
		a %= MOD;
		b >>= 1;
	}
	return res;
}
il Matrix operator * (const Matrix &A, const Matrix &B) {
	Matrix res;
	ll n = A.n, m = A.m, p = B.m;
	for (int i = 1; i <= n; i++)
		for (int j = 1; j <= p; j++) {
			res.a[i][j] = 0;
			for (int k = 1; k <= m; k++) {
				res.a[i][j] += (mul(A.a[i][k], B.a[k][j])) % MOD;
				res.a[i][j] %= MOD;
			}
		}
	res.n = n, res.m = p;
	return res;
}
il Matrix qpow(Matrix &A, ll b) {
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
	cin >> n >> MOD >> p >> q >> r >> t >> u >> v >> w >> x >> y >> z;
	ll ini[N][N] = {
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
		{0, p, 1, 1, q, 0, 0, 0, 0, r, t, 1},
		{0, 1, u, 1, 0, v, 0, 1, 0, 0, 0, 0},
		{0, 1, 1, x, 0, 0, y, 0, 1, 0, 1, 2},
		{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
		{0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0, w, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0, 0, z, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 1},
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1},
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}
	};
	rep(i, 1, 11)
	rep(j, 1, 11)
	A.a[i][j] = ini[i][j];
	A.n = A.m = 11;
	B = qpow(A, n - 2);
	C.a[1][1] = 3;
	C.a[2][1] = 3;
	C.a[3][1] = 3;
	C.a[4][1] = 1;
	C.a[5][1] = 1;
	C.a[6][1] = 1;
	C.a[7][1] = w;
	C.a[8][1] = z;
	C.a[9][1] = 1;
	C.a[10][1] = 1;
	C.a[11][1] = 1;
	C.n = 11, C.m = 1;
	D = B * C;
	cout << "nodgd " << D.a[1][1] << '\n';
	cout << "Ciocio " << D.a[2][1] << '\n';
	cout << "Nicole " << D.a[3][1] << '\n';
	//	cout<<mul(10,20);
	return 0;
}

/*
4 10007
2 1 1 1
2 2 3
1 1 2

*/
