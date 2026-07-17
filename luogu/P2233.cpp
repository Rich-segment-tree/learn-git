//	[HNOI2002] 公交车路线
#include <bits/stdc++.h>
using std::cin;
using std::cout;
using std::ios;
using ll = long long;
using ull = unsigned long long;
using uint = unsigned int;
using db = double;
using ldb = long double;
using str = std::string;
using pii = std::pair<int, int>;
using pll = std::pair<ll, ll>;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define mp make_pair
#define ft first
#define sd second
#define ppb pop_back
#define ppf pop_front
#define pb push_back
#define pf push_front
#define eb emplace_back
#define ef emplace_front
#define clr clear
#define ins insert
#define ers erase
#define Mem(a, b) memset(a, b, sizeof a)
#define Copy(a, b) memcpy(a, b, sizeof b)
#define Debug(x) std::cerr << #x << '=' << x << ' '
#define File(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
// #define int ll
// #define double ldb
const ll p = 1000;
const int N = 100;
class Matrix { // 矩阵
  public:
	ll a[N][N];
	ll n, m; // 行数, 列数
	Matrix(int n_, int m_): n(n_), m(m_) { Clear(); }
	Matrix(int n_, int m_, const ll(&b)[N][N]) : n(n_), m(m_) {
		*this = b;
	}
	void Clear() { Mem(a, 0); }
	Matrix &operator = (const ll(&b)[N][N]) {
		Clear();
		rep(i, 0, n) rep(j, 0, m)
		a[i][j] = b[i][j];
		return *this;
	}
	Matrix operator + (const Matrix &B) const {
		Matrix res(n, m);
		rep(i, 0, n) rep(j, 0, m)
		res.a[i][j] = a[i][j] + B.a[i][j];
		return res;
	}
	Matrix operator - (const Matrix &B) const {
		Matrix res(n, m);
		rep(i, 0, n) rep(j, 0, m)
		res.a[i][j] = a[i][j] - B.a[i][j];
		return res;
	}
	Matrix operator * (const int k) const {
		Matrix res(n, m);
		rep(i, 0, n) rep(j, 0, m)
		res.a[i][j] = a[i][j] * k;
		return res;
	}
	Matrix operator * (const Matrix &B) const {
		Matrix res(n, B.m);
		rep(i, 0, n) rep(j, 0, B.m)
		rep(k, 0, m)
		(res.a[i][j] += a[i][k] * B.a[k][j] % p) %= p;
		return res;
	}
	friend std::istream &operator >> (std::istream &in, Matrix &A) {
		rep(i, 0, A.n) rep(j, 0, A.m)
		in >> A.a[i][j];
		return in;
	}
	friend std::ostream &operator << (std::ostream &out, const Matrix &A) {
		rep(i, 0, A.n) {
			rep(j, 0, A.m)
			cout << A.a[i][j] << ' ';
			cout << '\n';
		}
		return out;
	}
};
Matrix Qpow(const Matrix &A, ll b) {
	Matrix res(A.n, A.m);
	rep(i, 0, res.n) res.a[i][i] = 1;
	Matrix k = A;
	for (; b; k = k * k, b >>= 1)
		if (b & 1) res = res * k;
	return res;
}
ll tmp1[N][N] = {
	{0, 1, 0, 0, 0, 0, 0, 1},
	{1, 0, 1, 0, 0, 0, 0, 0},
	{0, 1, 0, 1, 0, 0, 0, 0},
	{0, 0, 1, 0, 1, 0, 0, 0},
	{0, 0, 0, 0, 0, 0, 0, 0},
	{0, 0, 0, 0, 1, 0, 1, 0},
	{0, 0, 0, 0, 0, 1, 0, 1},
	{1, 0, 0, 0, 0, 0, 1, 0}
};
int n;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	Matrix A(8, 8, tmp1);
	cin >> n;
	A = Qpow(A, n);
	cout << A.a[0][4];
	return 0;
}