#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;

const int p = 1e9 + 7;
ll n, k;
ll fenzi, fenmu;
ll Qpow(ll a, ll b) {
	ll res = 1;
	for (; b; a = a * a % p, b >>= 1)
		if (b & 1) res = res * a % p;
	return res;
}
struct Matrix2 {
	ll m[2][2];
	Matrix2() { memset(m, 0, sizeof m); }
};
Matrix2 operator * (const Matrix2 &A, const Matrix2 &B) {
	Matrix2 res;
	for (int i = 0; i <= 1; ++i) {
		for (int k = 0; k <= 1; ++k) {
			for (int j = 0; j <= 1; ++j) {
				res.m[i][j] += A.m[i][k] * B.m[k][j] % p;
				res.m[i][j] %= p;
			}
		}
	}
	return res;
}
Matrix2 Qpow(Matrix2 A, ll b) {
	Matrix2 res = A; --b;
	for (; b; A = A * A, b >>= 1)
		if (b & 1) res = res * A;
	return res;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> k;
	if (k < n) {
		cout << 0;
		return 0;
	}
	fenmu = Qpow(k, n);
	if (n == 1) fenzi = 1;
	else if (n == 2) fenzi = 2;
	else {
		Matrix2 A;
		A.m[0][0] = 0; A.m[0][1] = 1;
		A.m[1][0] = 1; A.m[1][1] = 1;
		A = Qpow(A, n - 2);
		fenzi = (A.m[0][1] + A.m[1][1] * 2) % p;
	}
	cout << fenzi * Qpow(fenmu, p - 2) % p;
	return 0;
}
