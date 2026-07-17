#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
#define rep(i, a, b) for (int i = (a); i <= (b); ++i)
const int p = 1e9 + 7;
inline void ModAdd(ll &x, ll y) { x += y; if (x >= p) x -= p; }
class Matrix {
  public:
	int n, m;
	ll a[3][3];
	Matrix(): n(0), m(0) {}
	Matrix(int n_, int m_): n(n_), m(m_) { memset(a, 0, sizeof a); }
	Matrix(std::initializer_list<std::initializer_list<ll>> init) {
		n = init.size(); m = init.begin()->size();
		int i = 0, j;
		for (const auto& row : init) {
			j = 0;
			for (ll val : row) a[i][j++] = val;
			++i;
		}
	}
	Matrix &operator = (std::initializer_list<std::initializer_list<ll> > init) {
		*this = Matrix(init);
		return *this;
	}
	void Clear() { memset(a, 0, sizeof a); }
	ll* operator[](int x) {
		if (x < 0 || x >= n) assert(0);
		return a[x];
	}
	const ll* operator[](int x) const {
		if (x < 0 || x >= n) assert(0);
		return a[x];
	}
	Matrix operator + (const Matrix& B) const {
		if (n != B.n || m != B.m) assert(0);
		Matrix res(n, m);
		rep(i, 0, n - 1) rep(j, 0, m - 1) res.a[i][j] = a[i][j] + B.a[i][j];
		return res;
	}
	Matrix operator - (const Matrix& B) const {
		if (n != B.n || m != B.m) assert(0);
		Matrix res(n, m);
		rep(i, 0, n - 1) rep(j, 0, m - 1) res.a[i][j] = a[i][j] - B.a[i][j];
		return res;
	}
	Matrix operator * (ll k) const {
		Matrix res(n, m);
		rep(i, 0, n - 1) rep(j, 0, m - 1) res.a[i][j] = a[i][j] * k % p;
		return res;
	}
	Matrix operator * (const Matrix& B) const {
		if (m != B.n) assert(0);
		Matrix res(n, B.m);
		rep(i, 0, n - 1) rep(j, 0, B.m - 1) rep(k, 0, m - 1)
		ModAdd(res.a[i][j], a[i][k] * B.a[k][j] % p);
		return res;
	}
	friend std::istream &operator >> (std::istream &is, Matrix &A) {
		rep(i, 0, A.n - 1) rep(j, 0, A.m - 1) is >> A.a[i][j];
		return is;
	}
	friend std::ostream &operator << (std::ostream &os, const Matrix &A) {
		rep(i, 0, A.n - 1) {
			rep(j, 0, A.m - 1) os << A.a[i][j] << ' ';
			os << '\n';
		}
		return os;
	}
	Matrix Transpose() const {
		Matrix res(m, n);
		rep(i, 0, n - 1) rep(j, 0, m - 1) res.a[j][i] = a[i][j];
		return res;
	}
};
Matrix E(int n) {
	Matrix res(n, n);
	rep(i, 0, n - 1) res.a[i][i] = 1;
	return res;
}
Matrix Qpow(const Matrix& A, ll b) {
	assert(A.n == A.m);
	Matrix res = E(A.n);
	Matrix k = A;
	for (; b; k = k * k, b >>= 1)
		if (b & 1) res = res * k;
	return res;
}
Matrix Qpow(const Matrix& A, std::string &b) {
	assert(A.n == A.m);
	Matrix res = E(A.n);
	Matrix k[10];
	k[0] = res;
	for (int i = 1; i < 10; ++i) k[i] = k[i - 1] * A;
	for (int i = 0; b[i]; ++i) {
		char ch = b[i];
		Matrix tmp = res * res;
		Matrix tmp4 = tmp * tmp;
		Matrix tmp8 = tmp4 * tmp4;
		res = tmp8 * tmp * k[ch - '0'];
	}
	return res;
}
const int MAXN = 1e6 + 10;
std::string n, m;
int a, b, c, d;
void Minus1(std::string &s) {
	int len = s.size();
	--s[len - 1];
	for (int i = len - 1; i >= 0; --i) {
		if (s[i] < '0') {
			s[i] += 10;
			if (i - 1 >= 0)
				s[i - 1] -= 1;
		}
		else break;
	}
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m >> a >> b >> c >> d;
	Minus1(n), Minus1(m);
	Matrix A({{a, 0},
		{b, 1}});
	Matrix B({{c, 0},
		{d, 1}});
	Matrix C({{1, 1}});
	C = C * Qpow(Qpow(A, m) * B, n) * Qpow(A, m);
	cout << C[0][0];
	return 0;
}
