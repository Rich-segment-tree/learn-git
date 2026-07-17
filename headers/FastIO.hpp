// upd:2026/04/05

#ifndef RICH_FASTIO
#define RICH_FASTIO

#include "internal.hpp"
#include <cstdio>
#include <string>

namespace Rich {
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
template<class T> std::enable_if_t < internal::is_signed_int_v<T>, bool > Read(T &x) {
	bool neg = false; char ch = gc();
	for (; (ch < '0' || ch > '9') && ch != EOF; ch = gc()) if (ch == '-') neg = true;
	if (ch == EOF) return false;
	for (x = 0; '0' <= ch && ch <= '9'; ch = gc()) x = x * 10 + (ch - '0');
	if (neg) x = -x;
	return true;
}
template<class T> std::enable_if_t < internal::is_unsigned_int_v<T>, bool > Read(T &x) {
	char ch = gc();
	for (; (ch < '0' || ch > '9') && ch != EOF; ch = gc()) {}
	if (ch == EOF) return false;
	for (x = 0; '0' <= ch && ch <= '9'; ch = gc()) x = x * 10 + (ch - '0');
	return true;
}
template<class T> std::enable_if_t < internal::is_unsigned_int_v<T>, void > Write(T x) {
	static char buf[40]; short pos = 0;
	do buf[pos++] = x % 10 + '0', x /= 10; while (x > 0);
	while (pos) pc(buf[--pos]);
}
template<class T> std::enable_if_t < internal::is_signed_int_v<T>, void > Write(T x) {
	using U = internal::to_unsigned_t<T>;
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
}

#endif // RICH_FASTIO
