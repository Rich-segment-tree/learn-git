#include <bits/stdc++.h>
#define rep(i, a, b) for (auto i = (a), _end_ = (b); (i <= _end_); ++i)
#define rep1(i, a, b) for (auto i = (a), _end_ = (b); (i < _end_); ++i)
#define per(i, a, b) for (auto i = (a), _end_ = (b); (i >= _end_); --i)
#define per1(i, a, b) for (auto i = (a), _end_ = (b); (i > _end_); --i)
#define ft first
#define sd second
#define Mem(a, b) memset(a, b, sizeof a)
using std::cin; using std::cout;
namespace FastIO {
//#define LOCAL
#if defined(ONLINE_JUDGE) || !defined(LOCAL)
	constexpr static std::size_t ISZ = 1 << 22, OSZ = 1 << 22;
	char ibuf[ISZ], *ip1 = ibuf, *ip2 = ibuf, obuf[OSZ], *op = obuf;
	inline char GetChar() {
		if (ip1 == ip2) {
			ip2 = (ip1 = ibuf) + fread(ibuf, 1, ISZ, stdin);
			if (ip1 == ip2) return EOF;
		}
		return *ip1++;
	}
	inline void Flush() { if (op != obuf) { fwrite(obuf, 1, op - obuf, stdout); op = obuf; } }
	inline void PutChar(const char ch) { if (op == obuf + OSZ) Flush(); *op++ = ch; }
#define gc() GetChar()
#define pc(x) PutChar(x)
#else
#define gc() getchar()
#define pc(x) putchar(x)
#endif // ONLINE_JUDGE || !LOCAL
	template<class T> std::enable_if_t < std::is_signed<T>::value, bool > Read(T &x) {
		bool neg = false; char ch = gc();
		for (; (ch < '0' || ch > '9') && ch != EOF; ch = gc()) if (ch == '-') neg = true;
		if (ch == EOF) return false;
		for (x = 0; '0' <= ch && ch <= '9'; ch = gc()) x = x * 10 + (ch - '0');
		if (neg) x = -x;
		return true;
	}
	template<class T> std::enable_if_t < std::is_unsigned<T>::value, bool > Read(T &x) {
		char ch = gc();
		for (; (ch < '0' || ch > '9') && ch != EOF; ch = gc()) {}
		if (ch == EOF) return false;
		for (x = 0; '0' <= ch && ch <= '9'; ch = gc()) x = x * 10 + (ch - '0');
		return true;
	}
	template<class T> std::enable_if_t < std::is_unsigned<T>::value, void > Write(T x) {
		static char buf[40]; short pos = 0;
		do buf[pos++] = x % 10 + '0', x /= 10; while (x > 0);
		while (pos) pc(buf[--pos]);
	}
	template<class T> std::enable_if_t < std::is_signed<T>::value, void > Write(T x) {
		using U = std::make_unsigned_t<T>;
		if (x < 0) pc('-'), Write(static_cast<U>(-static_cast<U>(x)));
		else Write(static_cast<U>(x));
	}
	bool Read(char &ch) { while (isspace(ch = gc()) && ch != EOF); return ch != EOF; }
	void Write(const char ch) { pc(ch); }
	bool Read(char *s) { char ch; if (!Read(ch)) return false; for (; !isspace(ch) && ch != EOF; ch = gc()) * s++ = ch; *s = '\0'; return true; }
	void Write(char *s) { while (*s) pc(*s++); }
	void Write(const char *s) { while (*s) pc(*s++); }
	bool Read(std::string &s) { s.clear(); char ch; if (!Read(ch)) return false; for (; !isspace(ch) && ch != EOF; ch = gc()) s += ch; return true; }
	void Write(const std::string &s) { for (char ch : s) pc(ch); }
	bool Read(bool &b) { char ch; if (!Read(ch)) return false; return b = (ch != '0'), true; }
	void Write(bool b) { pc(b ? '1' : '0'); }
	template<class T1, class ...T2> int Read(T1 &x, T2 &...y) { return Read(x) + Read(y...); }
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
	QIO &operator >> (QIO &io, char *b) { return io.flag &= Read(b), io; }
	template<class T> QIO &operator >> (QIO &io, T &b) { return io.flag &= Read(b), io; }
	template<class T> QIO &operator << (QIO &io, T b) { return Write(b), io; }
} using FastIO::io;

using ll = long long;
const int MAXN = 5e5 + 5;
int n, m, c[MAXN], blo;
int L[MAXN], R[MAXN], bl[MAXN];
struct Que {
	int l, r, id;
	bool operator < (const Que &oth) {
		if (bl[l] != bl[oth.l]) return bl[l] < bl[oth.l];
		return r < oth.r;
	}
};
std::vector<Que> ask;
int cnt[MAXN], cntsave[MAXN];
int ans[MAXN];
void Solve() {
//	cin >> n >> m;
	io >> n >> m;
		blo = std::sqrt(MAXN);
	rep (i, 1, n) {
//		cin >> c[i];
		io >> c[i];
		bl[i] = (i - 1) / blo + 1;
	}
	rep (b, 1, bl[n]) {
		L[b] = (b - 1) * blo + 1;
		R[b] = std::min(n, b * blo);
	}
	rep (i, 1, m) {
		int l, r; io >> l >> r;
		ask.push_back({l, r, i});
	}
	std::sort(ask.begin(), ask.end());
	int curl = 0, curr = 0, curblo = 0;
	int lstmx = 0, lstans = 0, curmx = 0, curans = 0;
	for (auto &que : ask) {
		int ql = que.l, qr = que.r;
		if (bl[ql] != curblo) {
			curblo = bl[ql];
			curl = R[curblo] + 1;
			curr = R[curblo];
			lstmx = lstans = curmx = curans = 0;
			Mem(cnt, 0), Mem(cntsave, 0);
		}
		if (bl[ql] == bl[qr]) {
			int tmpans = 0, tmpmx = 0;
			rep (i, ql, qr) {
				int val = c[i];
				++cntsave[val];
				if (cntsave[val] > tmpmx) tmpans = val, tmpmx = cntsave[val];
			}
			ans[que.id] = (tmpmx * 2 > qr - ql + 1 ? tmpans : 0);
			rep (i, ql, qr) cntsave[c[i]] = 0;
			continue;
		}
		while (curr < qr) {
			++curr; int val = c[curr];
			++cnt[val];
			if (cnt[val] > curmx) curans = val, curmx = cnt[val];
		}
		lstmx = curmx, lstans = curans;
		rep (i, ql, curl - 1) {
			cntsave[c[i]] = cnt[c[i]];
		}
		while (curl > ql) {
			--curl; int val = c[curl];
			++cnt[val];
			if (cnt[val] > curmx) curans = val, curmx = cnt[val];
		}
		ans[que.id] = (curmx * 2 > qr - ql + 1 ? curans : 0);
		while (curl <= R[curblo]) {
			int val = c[curl];
			cnt[val] = cntsave[val];
			++curl;
		}
		curans = lstans; curmx = lstmx;
	}
	rep (i, 1, m) io << ans[i] << '\n';
}
void Clear() {
}
int main() {
//	cin.tie(nullptr)->sync_with_stdio(false);
	//freopen(".in", "r", stdin);
	//freopen(".out", "w", stdout);
	int t = 1;
	for (/*cin >> t*/; t--;) {
		Solve();
		//Clear();
	}
	return 0;
}
