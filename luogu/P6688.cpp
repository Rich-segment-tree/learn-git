// 可重集
#include <bits/stdc++.h>
#define tpl template<typename T>
#define il inline
using ull = unsigned long long;
//using std::cin; using std::cout;
const int MAXN = 1e6 + 5;
namespace FastIO {
//#define LOCAL
#if defined(ONLINE_JUDGE) || !defined(LOCAL)
	constexpr static std::size_t ISZ = 1 << 22, OSZ = 1 << 22;
	char ibuf[ISZ], *iptr1 = ibuf, *iptr2 = ibuf, obuf[OSZ], *optr = obuf;
	il char GetChar() {
		if (iptr1 == iptr2) {
			iptr2 = (iptr1 = ibuf) + fread(ibuf, 1, ISZ, stdin);
			if (iptr1 == iptr2) return EOF;
		}
		return *iptr1++;
	}
	il void Flush() { if (optr != obuf) { fwrite(obuf, 1, optr - obuf, stdout); optr = obuf; } }
	il void PutChar(const char ch) { if (optr == obuf + OSZ) Flush(); *optr++ = ch; }
#define gc() GetChar()
#define pc(x) PutChar(x)
#else
#define gc() getchar()
#define pc(x) putchar(x)
#endif // ONLINE_JUDGE || !LOCAL
	tpl il std::enable_if_t < std::is_signed<T>::value && std::is_integral<T>::value, bool > Read(T &x) {
		bool neg = false; char ch = gc();
		for (; (ch < '0' || ch > '9') && ch != EOF; ch = gc()) if (ch == '-') neg = true;
		if (ch == EOF) return false;
		for (x = 0; '0' <= ch && ch <= '9'; ch = gc()) x = x * 10 + (ch - '0');
		if (neg) x = -x;
		return true;
	}
	tpl il std::enable_if_t < std::is_unsigned<T>::value && std::is_integral<T>::value, bool > Read(T &x) {
		char ch = gc();
		for (; (ch < '0' || ch > '9') && ch != EOF; ch = gc()) {}
		if (ch == EOF) return false;
		for (x = 0; '0' <= ch && ch <= '9'; ch = gc()) x = x * 10 + (ch - '0');
		return true;
	}
	tpl il std::enable_if_t < std::is_unsigned<T>::value && std::is_integral<T>::value, void > Write(T x) {
		static char buf[40]; short pos = 0;
		do buf[pos++] = x % 10 + '0', x /= 10; while (x > 0);
		while (pos) pc(buf[--pos]);
	}
	tpl il std::enable_if_t < std::is_signed<T>::value && std::is_integral<T>::value, void > Write(T x) {
		using U = std::make_unsigned_t<T>;
		if (x < 0) pc('-'), Write(static_cast<U>(-static_cast<U>(x)));
		else Write(static_cast<U>(x));
	}
	il bool Read(char &ch) { while (isspace(ch = gc()) && ch != EOF); return ch != EOF; }
	il void Write(const char ch) { pc(ch); }
	il bool Read(char *s) { char ch; if (!Read(ch)) return false; for (; !isspace(ch) && ch != EOF; ch = gc()) * s++ = ch; *s = '\0'; return true; }
	il void Write(char *s) { while (*s) pc(*s++); }
	il void Write(const char *s) { while (*s) pc(*s++); }
	template<typename T1, typename ...T2> il int Read(T1 &x, T2 &...y) { return Read(x) + Read(y...); }
#undef gc
#undef pc
	struct QIO {
		bool flag = true;
		~QIO() {
#if defined(ONLINE_JUDGE) || !defined(LOCAL)
			Flush();
#endif
		}
		operator bool() const { return flag; }
	} io;
	il QIO &operator >> (QIO &io, char *b) { return io.flag &= Read(b), io; }
	tpl il QIO &operator >> (QIO &io, T &b) { return io.flag &= Read(b), io; }
	tpl il QIO &operator << (QIO &io, T b) { return Write(b), io; }
} using FastIO::io;
ull Qpow(ull a, ull b, ull mod) {
	ull res = 1;
	for (; b > 0; a = a * a % mod, b >>= 1)
		if (b & 1) res = res * a % mod;
	return res;
}
int n, q, a[MAXN];
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
struct Sgt {
	ull base, mod;
	Sgt(ull base_, ull mod_): base(base_), mod(mod_) {}
	struct Node {
		ull s, mn;
	} t[MAXN << 2];
	Node Merge(const Node &l, const Node &r) {
		Node res;
		res.s = l.s + r.s;
		if (res.s >= mod) res.s -= mod;
		res.mn = std::min(l.mn, r.mn);
		return res;
	}
	void BuildTree(int p, int l, int r) {
		if (l == r) {
			t[p].s = Qpow(base, a[l], mod);
			t[p].mn = a[l];
			return;
		}
		BuildTree(lson), BuildTree(rson);
		t[p] = Merge(t[ls], t[rs]);
	}
	void Modify(int p, int l, int r, int x, int v) {
		if (l == r) {
			t[p].s = Qpow(base, v, mod);
			t[p].mn = v;
			return;
		}
		if (x <= mid) Modify(lson, x, v);
		else Modify(rson, x, v);
		t[p] = Merge(t[ls], t[rs]);
	}
	Node Query(int p, int l, int r, int x, int y) {
		if (x <= l && r <= y) return t[p];
		if (y <= mid) return Query(lson, x, y);
		if (x > mid) return Query(rson, x, y);
		return Merge(Query(lson, x, y), Query(rson, x, y));
	}
} ;
Sgt T1(13331, 1e9 + 7), T2(131, 1e9 + 9);
int main() {
//	cin.tie(nullptr)->sync_with_stdio(false);
	io >> n >> q;
	for (int i = 1; i <= n; ++i) io >> a[i];
	T1.BuildTree(1, 1, n);
	T2.BuildTree(1, 1, n);
	while (q--) {
		int op; io >> op;
		if (op == 0) {
			int x, y; io >> x >> y;
			T1.Modify(1, 1, n, x, y);
			T2.Modify(1, 1, n, x, y);
			a[x] = y;
		}
		if (op == 1) {
			int l1, r1, l2, r2;
			io >> l1 >> r1 >> l2 >> r2;
			auto q1 = T1.Query(1, 1, n, l1, r1), q2 = T1.Query(1, 1, n, l2, r2);
			if (q1.mn > q2.mn) std::swap(q1, q2);
			int k = q2.mn - q1.mn;
			bool f1 = (q1.s * Qpow(T1.base, k, T1.mod) % T1.mod == q2.s);
			
			q1 = T2.Query(1, 1, n, l1, r1), q2 = T2.Query(1, 1, n, l2, r2);
			if (q1.mn > q2.mn) std::swap(q1, q2);
			k = q2.mn - q1.mn;
			bool f2 = (q1.s * Qpow(T2.base, k, T2.mod) % T2.mod == q2.s);
			io << ((f1 && f2) ? "YES\n" :"NO\n");
		}
	}
	return 0;
}
