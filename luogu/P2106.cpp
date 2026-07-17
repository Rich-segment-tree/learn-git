//Sam�� (sam)
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
#define int ll
//ifstream is("sam.in",ios::in);
//ofstream os("sam.out",ios::out);
//#define cin is
//#define cout os
const int N = 15, MOD = 1000000007;
int n;
int dp[1000010][15];
struct Matrix {
	ll a[N][N];
	ll n, m;//����,����
	Matrix(int n_ = 0, int m_ = 0): n(n_), m(m_) {
		for (int i = 1; i <= n_; ++i)
			for (int j = 1; j <= m_; ++j)
				a[i][j] = 0;
	}
	void write() {
		for (int i = 1; i <= n; ++i) {
			for (int j = 1; j <= m; ++j)
				cout << a[i][j] << ' ';
			cout << '\n';
		}
	}
	Matrix operator * (const Matrix &B) {
		Matrix res(n, B.m);
		for (int i = 1; i <= n; ++i)
			for (int j = 1; j <= B.m; ++j) {
				res.a[i][j] = 0;
				for (int k = 1; k <= m; ++k) {
					res.a[i][j] += a[i][k] * B.a[k][j];
					res.a[i][j] %= MOD;
				}
			}
		return res;
	}
};
Matrix qpow(Matrix A, ll b) {
	Matrix res = A, k = A;
	b--;
	while (b) {
		if (b & 1) res = res * k;
		k = k * k;
		b >>= 1;
	}
	return res;
}
void Solve() {
	Matrix A(10, 10), B(10, 1);
	for (int i = 1; i <= 10; ++i) {
		for (int j = -2; j <= 2; ++j) {
			if (1 <= i + j && i + j <= 10)
				A.a[i][i + j] = 1;
		}
	}
	A = qpow(A, n - 1);
	//	A.write();
	for (int i = 1; i <= 10; ++i)
		B.a[i][1] = 1;
	B = A * B;
	//	B.write();
	int ans = 0;
	for (int i = 2; i <= 10; ++i)
		ans += B.a[i][1], ans %= MOD;
	cout << ans << '\n';
}
void baoli() {
	for (int i = 1; i <= n; ++i)
		for (int j = 0; j <= 9; ++j) {
			if (i == 1) {
				dp[i][j] = 1;
				continue;
			}
			for (int k = -2; k <= 2; ++k) {
				if (0 <= j + k && j + k <= 9) {
					dp[i][j] += dp[i - 1][j + k];
					dp[i][j] %= MOD;
				}
			}
		}
	int ans = 0;
	for (int i = 1; i <= 9; ++i)
		ans += dp[n][i], ans %= MOD;
	cout << ans << '\n';
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n;
	if (n == 1)
		return cout << 10, 0;
	//	baoli();
	Solve();
	//	cout<<LLONG_MAX;
	return 0;
}

