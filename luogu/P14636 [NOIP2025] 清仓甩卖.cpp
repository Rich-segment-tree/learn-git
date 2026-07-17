#include <bits/stdc++.h>
using std::cin; using std::cout;
using uint = unsigned int; using ull = unsigned long long;

template<const uint m>
class Modint {
	uint v;
	static constexpr Modint Raw(uint x) noexcept { Modint res; res.v = x; return res; }
  public:
	constexpr Modint() noexcept : v(0) {}
	template<typename T, std::enable_if_t<std::is_signed<T>::value>* = nullptr>
	constexpr Modint(T x) noexcept {
		if (x >= 0 && static_cast<std::make_unsigned_t<T> >(x) < m) v = static_cast<uint>(x);
		else x %= m, v = static_cast<uint>(x < 0 ? x + m : x);
	}
	constexpr Modint operator + (const Modint &x) const noexcept { uint res = v + x.v; return Raw(res >= m ? res - m : res); }
	constexpr Modint operator - (const Modint &x) const noexcept { return Raw(v < x.v ? v + m - x.v : v - x.v); }
	constexpr Modint operator * (const Modint &x) const noexcept { return Raw(static_cast<uint>(static_cast<ull>(v) * x.v % m)); }
	constexpr Modint &operator += (const Modint &x) noexcept { return *this = *this + x; }
	friend std::ostream &operator << (std::ostream &os, const Modint &x) { return os << x.v; }
};

using mint = Modint<998244353>;
const int MAXN = 5e3 + 5;
mint c[MAXN][MAXN];
mint bit[MAXN];
void Init() {
	for (int i = 0; i < MAXN; ++i) {
		c[i][0] = c[i][i] = 1;
		for (int j = 1; j < i; ++j)
			c[i][j] = c[i - 1][j] + c[i - 1][j - 1];
	}
	bit[0] = 1;
	for (int i = 1; i < MAXN; ++i) bit[i] = bit[i - 1] * 2;
}
int n, m, a[MAXN];
mint C(int n, int m) {
	if (n < 0 || m < 0 || n < m) return 0;
	return c[n][m];
}
void Solve() {
	cin >> n >> m;
	for (int i = 1; i <= n; ++i) cin >> a[i];
	std::sort(a + 1, a + n + 1, [](int &x, int &y) { return x > y; });
	mint ans;
	for (int x = 1; x <= n; ++x) {
		int z = n + 1;
		for (int y = x + 1; y <= n; ++y) {
			if (a[y] * 2 <= a[x] || a[x] == a[y]) continue;
			while (a[x] > a[y] + a[z - 1] && z > 1) --z;
			z = std::max(z, y - 1);
			int A = x - 1, B = y - x - 1;
			ans += C(A + B, m - 2 - A) * bit[n - z + 1];
		}
	}
	cout << (bit[n] - ans) << '\n';
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	int cc, T; cin >> cc >> T;
	Init();
	while (T--) {
		Solve();
	}
	return 0;
}
