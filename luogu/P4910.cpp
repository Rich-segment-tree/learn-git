//帕秋莉的手环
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

//ifstream is("C.in",ios::in);
//ofstream os("C.out",ios::out);
//#define cin is
//#define cout os
#define N 5
ll n, MOD = 1000000007;
struct Matrix {
	ll a[N][N];
	ll n, m; //行数，列数
} A, B, C, D;
il Matrix operator * (const Matrix &A, const Matrix &B) {
	Matrix res;
	ll n = A.n, m = A.m, p = B.m;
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
int t;
int main() {
	//	cin.tie(0);
	//	cout.tie(0);
	cin >> t;
	while (t--) {
		cin >> n;
		A.a[1][1] = 1;
		A.a[1][2] = 1;
		A.a[2][1] = 1;
		A.a[2][2] = 0;
		A.n = A.m = 2;
		if (n == 2) {
			cout << 3 << '\n';
			continue;
		}
		else if (n == 1) {
			cout << 1 << '\n';
			continue;
		}
		B = qpow(A, n - 2);
		C.a[1][1] = 3, C.a[2][1] = 1;
		C.n = 2, C.m = 1;
		D = B * C;
		cout << D.a[1][1] << '\n';
	}
	return 0;
}
