// upd: 2026/02/06

#ifndef Rich_MATRIX
#define Rich_MATRIX

#include <iostream>
#include <cstring>
#include <cassert>
#include <initializer_list>

namespace Rich {
class Matrix {
	using ll = long long;
  public:
	int n, m;
	ll a[100][100];
	void Clear() noexcept { memset(a, 0, sizeof a); }
	Matrix() noexcept : n(0), m(0) { Clear(); }
	Matrix(int n_, int m_) noexcept : n(n_), m(m_) { Clear(); }
	Matrix(std::initializer_list<std::initializer_list<ll> > init) {
		Clear();
		n = init.size(); m = init.begin()->size();
		int i = 0, j;
		for (const auto &row : init) {
			assert((int)row.size() == m);
			j = 0;
			for (ll val : row) a[i][j++] = val;
			++i;
		}
	}
	Matrix &operator = (std::initializer_list<std::initializer_list<ll> > init) { *this = Matrix(init); return *this; }
	ll* operator[](int x) { assert(0 <= x && x < n); return a[x]; }
	const ll* operator[](int x) const { assert(0 <= x && x < n); return a[x]; }
	Matrix operator + (const Matrix &B) const {
		assert(n == B.n && m == B.m);
		Matrix res(n, m);
		for (int i = 0; i < n; ++i) for (int j = 0; j < m; ++j) res.a[i][j] = a[i][j] + B.a[i][j];
		return res;
	}
	Matrix operator - (const Matrix &B) const {
		assert(n == B.n && m == B.m);
		Matrix res(n, m);
		for (int i = 0; i < n; ++i) for (int j = 0; j < m; ++j) res.a[i][j] = a[i][j] - B.a[i][j];
		return res;
	}
	Matrix operator * (ll k) const noexcept {
		Matrix res(n, m);
		for (int i = 0; i < n; ++i) for (int j = 0; j < m; ++j) res.a[i][j] = a[i][j] * k;
		return res;
	}
	friend Matrix operator * (ll k, const Matrix &A) noexcept { return A * k; }
	Matrix operator * (const Matrix &B) const {
		assert(m == B.n);
		Matrix res(n, B.m);
		for (int i = 0; i < n; ++i) for (int k = 0; k < m; ++k) for (int j = 0; j < B.m; ++j) res.a[i][j] += a[i][k] * B.a[k][j];
		return res;
	}
	Matrix &operator += (const Matrix &B) noexcept { return *this = *this + B; }
	Matrix &operator -= (const Matrix &B) noexcept { return *this = *this - B; }
	Matrix &operator *= (ll k) noexcept { return *this = *this * k; }
	Matrix &operator *= (const Matrix &B) noexcept { return *this = *this * B; }
	bool operator == (const Matrix &B) const {
		if (n != B.n || m != B.m) return false;
		for (int i = 0; i < n; ++i) for (int j = 0; j < m; ++j) if (a[i][j] != B.a[i][j]) return false;
		return true;
	}
	bool operator != (const Matrix &B) const { return !(*this == B); }
	friend std::istream &operator >> (std::istream &is, Matrix &A) {
		for (int i = 0; i < A.n; ++i) for (int j = 0; j < A.m; ++j) is >> A.a[i][j];
		return is;
	}
	friend std::ostream &operator << (std::ostream &os, const Matrix &A) {
		for (int i = 0; i < A.n; ++i) {
			for (int j = 0; j < A.m; ++j) os << A.a[i][j] << ' ';
			os << '\n';
		}
		return os;
	}
	Matrix Transpose() const noexcept {
		Matrix res(m, n);
		for (int i = 0; i < n; ++i)
			for (int j = 0; j < m; ++j)
				res.a[j][i] = a[i][j];
		return res;
	}
	static Matrix E(int n) {
		Matrix res(n, n);
		for (int i = 0; i < n; ++i) res.a[i][i] = 1;
		return res;
	}
	static Matrix Qpow(const Matrix &A, long long b) {
		assert(A.n == A.m);
		Matrix res = Matrix::E(A.n);
		Matrix k = A;
		for (; b; k = k * k, b >>= 1)
			if (b & 1) res = res * k;
		return res;
	}
	static Matrix Qpow(const Matrix &A, const std::string &b) {
		assert(A.n == A.m && !b.empty());
		Matrix res = Matrix::E(A.n);
		Matrix k[10];
		k[0] = res;
		for (int i = 1; i < 10; ++i) k[i] = k[i - 1] * A;
		for (auto ch : b) {
			Matrix res2 = res * res;
			Matrix res4 = res2 * res2;
			Matrix res8 = res4 * res4;
			Matrix res10 = res8 * res2;
			res = res10 * k[ch - '0'];
		}
		return res;
	}
};

} // namespace Rich
#endif // Rich_MATRIX
