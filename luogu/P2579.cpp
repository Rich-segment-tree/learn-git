#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
#define rep(i, a, b) for (int i = (a); i <= (b); ++i)
const int p = 10000;
void ModAdd(ll &x, ll y) { x += y; if (x >= p) x -= p; }
class Matrix {
  public:
	int n, m;
	ll a[55][55];
	void Clear() { memset(a, 0, sizeof a); }
	Matrix(): n(0), m(0) { Clear(); }
	Matrix(int n_, int m_): n(n_), m(m_) { Clear(); }
	Matrix operator * (const Matrix &B) {
		Matrix res(n, B.m);
		rep(i, 0, n - 1) rep(j, 0, B.m - 1) rep(k, 0, m - 1)
		ModAdd(res.a[i][j], a[i][k] * B.a[k][j] % p);
		return res;
	}
};
Matrix E(int n) {
	Matrix res(n, n);
	rep(i, 0, n - 1) res.a[i][i] = 1;
	return res;
}
Matrix Qpow(const Matrix &A, ll b) {
	Matrix res(A.n, A.m);
	rep(i, 0, res.n - 1) res.a[i][i] = 1;
	Matrix k = A;
	for (; b > 0; b >>= 1, k = k * k)
		if (b & 1) res = res * k;
	return res;
}
int n, m, s, t, k, nfish;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m >> s >> t >> k;
	Matrix path(n, n), A[13], B = E(n);
	rep(i, 1, m) {
		int x, y; cin >> x >> y;
		++path.a[x][y];
		++path.a[y][x];
	}
	A[0] = E(n); rep(i, 1, 12) A[i] = path;
	cin >> nfish;
	rep(i, 1, nfish) {
		int T; cin >> T;
		int p[4];
		rep(i, 0, T - 1) cin >> p[i];
		rep(j, 1, 12) {
			rep(k, 0, n - 1) {
				A[j].a[k][p[j % T]] = 0;
			}
		}
	}
	rep(i, 1, 12) B = B * A[i];
	B = Qpow(B, k / 12); k %= 12;
	rep(i, 1, k) B = B * A[i];
	cout << B.a[s][t];
	return 0;
}
