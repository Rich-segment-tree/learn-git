//[NOIP2020] 排水系统
#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
using lll = __int128;
std::ostream &operator << (std::ostream &os, unsigned __int128 x) { static char buf[40]; short pos = 0; do buf[pos++] = '0' + (x % 10), x /= 10; while (x > 0); while (pos > 0) os << buf[--pos]; return os; }
std::ostream &operator << (std::ostream &os, __int128 x) { if (x < 0) return os << '-' << static_cast<unsigned __int128>(-x); else return os << static_cast<unsigned __int128>(x); }
template<class T = int>
class ChainForwardStar {
	using weight_type = T;
	using size_type = std::size_t;
	using point_type = unsigned int;
	using edge_type = int;
  public:
	struct Edge { edge_type nx; point_type v; weight_type w; };
	std::vector<edge_type> h;
	std::vector<Edge> e;
	constexpr ChainForwardStar(size_type pt = 0, size_type ed = 0) noexcept : h(pt, -1) { if (ed > 0) e.reserve(ed); }
	void ResizePoint(size_type pt) noexcept { if (pt >= h.size()) h.resize(std::max(pt + 1, h.size() + h.size() / 2), -1); }
	void ResizeEdge(size_type ed) noexcept { if (ed > e.capacity()) e.reserve(ed); }
	void Resize(size_type pt, size_type ed) noexcept { ResizePoint(pt); ResizeEdge(ed); }
	void Clear() noexcept { e.clear(); std::fill(h.begin(), h.end(), -1); }
	void AddEdge(point_type u, point_type v, weight_type w = 1) noexcept { ResizePoint(static_cast<size_type>(std::max(u, v))); e.push_back({h[u], v, w}); h[u] = e.size() - 1; }
	void AddEdgeUndir(point_type u, point_type v, weight_type w = 1) noexcept { AddEdge(u, v, w); AddEdge(v, u, w); }
	template<class Func>
	void ForEach(point_type u, Func func) const noexcept { if (static_cast<size_type>(u) >= h.size()) return; for (edge_type i = h[u]; i != -1; i = e[i].nx) func(e[i].v, e[i].w); }
};
ChainForwardStar<> C;
template<class T>
class Frac {
  private:
	using value_type = T;
	
	constexpr value_type Gcd(value_type x, value_type y) const noexcept {
		for (; y; x %= y, std::swap(x, y)) {}
		return x < 0 ? -x : x;
	}
	constexpr value_type Lcm(value_type x, value_type y) const noexcept {
		return x / Gcd(x, y) * y;
	}
	constexpr void Reduce() noexcept {
		value_type gcd = Gcd(a, b);
		a /= gcd; b /= gcd;
		if (b < 0) a = -a, b = -b;
	}

  public:
	value_type a, b;
	constexpr Frac() noexcept : a(0), b(1) {}
	constexpr Frac(value_type a_) noexcept : a(a_), b(1) {}
	constexpr Frac(value_type a_, value_type b_) noexcept : a(a_), b(b_) { Reduce(); }

	constexpr Frac operator + (const Frac &oth) const noexcept {
		value_type l = Lcm(b, oth.b);
		value_type na = a * (l / b) + oth.a * (l / oth.b);
		return Frac(na, l);
	}
	constexpr Frac operator - (const Frac &oth) const noexcept {
		value_type l = Lcm(b, oth.b);
		value_type na = a * (l / b) - oth.a * (l / oth.b);
		return Frac(na, l);
	}
	constexpr Frac operator * (const Frac &oth) const noexcept { return Frac(a * oth.a, b * oth.b); }
	constexpr Frac operator / (const Frac &oth) const noexcept { return Frac(a * oth.b, b * oth.a); }

	constexpr Frac &operator += (const Frac &oth) noexcept { return *this = *this + oth; }
	constexpr Frac &operator -= (const Frac &oth) noexcept { return *this = *this - oth; }
	constexpr Frac &operator *= (const Frac &oth) noexcept { return *this = *this * oth; }
	constexpr Frac &operator /= (const Frac &oth) noexcept { return *this = *this / oth; }

	friend constexpr Frac operator + (value_type x, const Frac &y) noexcept { return Frac(x) + y; }
	friend constexpr Frac operator - (value_type x, const Frac &y) noexcept { return Frac(x) - y; }
	friend constexpr Frac operator * (value_type x, const Frac &y) noexcept { return Frac(x) * y; }
	friend constexpr Frac operator / (value_type x, const Frac &y) noexcept { return Frac(x) / y; }

	constexpr bool operator == (const Frac &oth) const noexcept { return a == oth.a && b == oth.b; }
	constexpr bool operator != (const Frac &oth) const noexcept { return !(*this == oth); }
	constexpr bool operator < (const Frac &oth) const noexcept { return a * oth.b < oth.a * b; }
	constexpr bool operator > (const Frac &oth) const noexcept { return oth < *this; }
	constexpr bool operator <= (const Frac &oth) const noexcept { return !(*this > oth); }
	constexpr bool operator >= (const Frac &oth) const noexcept { return !(*this < oth); }

	friend std::istream &operator >> (std::istream &is, Frac &f) {
		is >> f.a;
		if (is.peek() == '/') {
			char ch;
			is >> ch >> f.b;
			f.Reduce();
		}
		else f.b = 1;
		return is;
	}
	friend std::ostream &operator << (std::ostream &os, const Frac f) {
		if (f.b == 1) os << f.a;
		else os << f.a << '/' << f.b;
		return os;
	}
};
const int MAXN = 1e5 + 10, MAXM = 15;
int n, m;
int dout[MAXN], din[MAXN];
Frac<__int128> ans[MAXN];
void Topo() {
	std::queue<int> q;
	for (int i = 1; i <= n; ++i) {
		if (!din[i]) q.push(i), ans[i] = 1;
	}
	while (!q.empty()) {
		int u = q.front(); q.pop();
		C.ForEach(u, [&](int v, int w) {
			ans[v] += ans[u] / dout[u];
			if (!--din[v]) q.push(v);
		});
		if (dout[u]) ans[u] = 0;
	}
}
void Solve() {
	cin >> n >> m;
	C.Resize(MAXN, MAXN * 5);
	for (int i = 1; i <= n; ++i) {
		cin >> dout[i];
		for (int j = 1; j <= dout[i]; ++j) {
			int x; cin >> x;
			C.AddEdge(i, x);
			++din[x];
		}
	}
	Topo();
	for (int i = 1; i <= n; ++i) {
		if (ans[i] != 0) {
			cout << ans[i].a << ' ' << ans[i].b << '\n';
		}
	}
}
int main() {
	int t = 1;
	for (/*cin >> t*/; t--;) {
		Solve(); 
	}
	return 0;
}
