// [SDOI2009] HH 去散步
#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
const int p = 45989;
void ModAdd(ll &x, ll y) { if ((x += y) >= p) x -= p; }
class Matrix {
  public:
	int n, m;
	ll a[121][121];
	Matrix(int n_, int m_): n(n_), m(m_) { memset(a, 0, sizeof a); }
	Matrix operator * (const Matrix &B) const {
		assert(m == B.n);
		Matrix res(n, B.m);
		for (int i = 0; i < n; ++i)
			for (int j = 0; j < B.m; ++j)
				for (int k = 0; k < m; ++k)
					ModAdd(res.a[i][j], a[i][k] * B.a[k][j] % p);
		return res;
	}
};
Matrix Qpow(const Matrix &A, ll b) {
	Matrix res(A.n, A.m);
	for (int i = 0; i < A.n; ++i) res.a[i][i] = 1;
	auto k = A;
	for (; b > 0; k = k * k, b >>= 1)
		if (b & 1) res = res * k;
	return res;
}
int n, m, t, a, b;
struct Edge {
	int u, v;
} e[121];
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m >> t >> a >> b;
	if (t == 0) return cout << (a == b ? 1 : 0), 0;
	for (int i = 0; i < m; ++i) {
		int x, y; cin >> x >> y;
		e[i * 2] = {x, y};
		e[i * 2 + 1] = {y, x};
	}
	Matrix A(m << 1, m << 1);
	for (int i = 0; i < m * 2; ++i) {
		for (int j = 0; j < m * 2; ++j) {
			if (i == j || (i ^ 1) == j) continue;
			if (e[i].v == e[j].u) A.a[i][j] = 1;
		}
	}
	Matrix init(1, m << 1);
	for (int i = 0; i < m * 2; ++i) {
		if (e[i].u == a) init.a[0][i] = 1;
	}
	A = Qpow(A, t - 1);
	auto Mans = init * A;
	ll ans = 0;
	for (int i = 0; i < m * 2; ++i)
		if (e[i].v == b)
			ModAdd(ans, Mans.a[0][i]);
	cout << ans;
	return 0;
}
