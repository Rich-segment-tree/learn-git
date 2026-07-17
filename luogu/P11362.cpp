#include <bits/stdc++.h>
using ll = long long;
using std::cin;
using std::cout;
using std::max;
using std::min;
using std::swap;

const int MAXN = 1e5 + 10, P = 1e9 + 7;
int n, m;
ll v;
inline void ModAdd(ll &x, ll y) { if ((x += y) >= P) x -= P; }
struct Matrix {
	ll a[2][2];
	Matrix() { memset(a, 0, sizeof a); }
	Matrix operator * (const Matrix &oth) const {
		Matrix res;
		for (int i = 0; i < 2; ++i)
			for (int j = 0; j < 2; ++j)
				for (int k = 0; k < 2; ++k)
					ModAdd(res.a[i][j], a[i][k] * oth.a[k][j] % P);
		return res;
	}
	friend std::ostream &operator << (std::ostream &os, Matrix x) {
		for (int i = 0; i < 2; ++i) {
			for (int j = 0; j < 2; ++j) os << std::setw(5) << x.a[i][j];
			os << '\n';
		}
		return os;
	}
};
Matrix Qpow(Matrix A, int b) {
	Matrix res;
	res.a[0][0] = res.a[1][1] = 1;
	if (b <= 0) return res;
	for (; b; A = A * A, b >>= 1)
		if (b & 1) res = res * A;
	return res;
}
void Solve() {
	std::unordered_map<int, int> lim;
	std::vector<int> bound;
	cin >> n >> m >> v;
	for (int i = 1; i <= m; ++i) {
		int c, d; cin >> c >> d;
		if (lim.find(c) == lim.end()) lim[c] = d;
		else if (lim[c] != d) {
			cout << 0 << '\n';
			return;
		}
		bound.emplace_back(c);
	}
	std::sort(bound.begin(), bound.end());
	bound.erase(std::unique(bound.begin(), bound.end()), bound.end());
	Matrix st;
	if (lim[1]) st.a[1][0] = 1;
	else st.a[0][0] = 1;
	Matrix t1, t2;
	t1.a[0][0] = 0, t1.a[0][1] = 0;
	t1.a[1][0] = v * v % P, t1.a[1][1] = (1 + v * (v - 1)) % P;
	t2.a[0][0] = v * v % P, t2.a[0][1] = v * (v - 1) % P;
	t2.a[1][0] = 0, t2.a[1][1] = v % P;
	int lst = 1;
	for (int now : bound) {
		if (now == 1) continue;
		st = Qpow(t2, now - 1 - lst) * st;
		st = t1 * st;
		lst = now;
	}
	st = Qpow(t2, n - lst) * st;
	cout << (st.a[0][0] + st.a[1][0]) % P << '\n';
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	int t; cin >> t;
	while (t--) Solve();
	return 0;
}
