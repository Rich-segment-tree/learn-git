#include <bits/stdc++.h>
using namespace std;
namespace IO {
constexpr int Z = 1 << 23;
class InputHelper {
  private:
	char ibuf[Z], *p1, *p2;
	inline char getchar() noexcept {
		return (p1 == p2 ? (p2 = (p1 = ibuf) + fread(ibuf, 1, Z, stdin)) : p1), *p1++;
	}

  public:
	inline InputHelper() noexcept {
		p1 = p2 = ibuf;
	}
	inline ~InputHelper() = default;
	template <typename Ty, typename = typename std::enable_if<is_same<char, Ty>::value>::type, typename = typename std::enable_if<is_same<char, Ty>::value>::type, typename = typename std::enable_if<true>::type>
	inline friend InputHelper & operator>>(InputHelper &in, Ty &c) noexcept {
		do
			c = in.getchar();
		while (c < 33 || c > 126);
		return in;
	}
	inline friend InputHelper &operator>>(InputHelper &in, string &str) noexcept {
		str = "";
		char c;
		do
			c = in.getchar();
		while (c < 33 || c > 126);
		do
			str += c, c = in.getchar();
		while (!(c < 33 || c > 126));
		return in;
	}
	inline friend InputHelper &operator>>(InputHelper &in, char *str) noexcept {
		char c;
		do
			c = in.getchar();
		while (c < 33 || c > 126);
		do
			*str++ = c, c = in.getchar();
		while (!(c < 33 || c > 126));
		return in;
	}
	template < typename Ty, typename = typename std::enable_if < is_same<int16_t, Ty>::value || is_same<int32_t, Ty>::value || is_same<int64_t, Ty>::value >::type >
	inline friend InputHelper & operator>>(InputHelper &in, Ty &x) noexcept {
		x = 0;
		bool flag = false;
		char c = in.getchar();
		while (c < '0' || c > '9') {
			if (c == '-')
				flag = true;
			c = in.getchar();
		}
		while (c >= '0' && c <= '9') {
			x = (x << 3) + (x << 1) + c - '0';
			c = in.getchar();
		}
		x = flag ? -x : x;
		return in;
	}
	template < typename Ty, typename = typename std::enable_if < is_same<uint16_t, Ty>::value || is_same<uint32_t, Ty>::value || is_same<uint64_t, Ty>::value >::type, typename = typename enable_if<true>::type >
	inline friend InputHelper & operator>>(InputHelper &in, Ty &x) noexcept {
		x = 0;
		char c = in.getchar();
		while (c < '0' || c > '9')
			c = in.getchar();
		while (c >= '0' && c <= '9') {
			x = (x << 3) + (x << 1) + c - '0';
			c = in.getchar();
		}
		return in;
	}
} in;
class OutputHelper {
  private:
	char obuf[Z], *p;
	char sta[40];
	int top;
	inline void putchar(char c) noexcept {
		(p == obuf + Z ? p = obuf, fwrite(obuf, 1, Z, stdout) : 0), *p++ = c;
	}
	inline void flush() noexcept {
		fwrite(obuf, 1, p - obuf, stdout);
	}

  public:
	inline OutputHelper() noexcept {
		p = obuf;
	}
	inline ~OutputHelper() noexcept {
		flush();
	}
	template <typename Ty, typename = typename std::enable_if<is_same<char, Ty>::value>::type, typename = typename std::enable_if<is_same<char, Ty>::value>::type, typename = typename std::enable_if<true>::type>
	inline friend OutputHelper & operator<<(OutputHelper &out, Ty c) noexcept {
		return out.putchar(c), out;
	}
	inline friend OutputHelper &operator<<(OutputHelper &out, const string &str) noexcept {
		for (char c : str)
			out.putchar(c);
		return out;
	}
	inline friend OutputHelper &operator<<(OutputHelper &out, string &str) noexcept {
		for (char c : str)
			out.putchar(c);
		return out;
	}
	inline friend OutputHelper &operator<<(OutputHelper &out, char *str) noexcept {
		for (char c = *str; c; c = *++str)
			out.putchar(c);
		return out;
	}
	inline friend OutputHelper &operator<<(OutputHelper &out, const char *str) noexcept {
		for (char c = *str; c; c = *++str)
			out.putchar(c);
		return out;
	}
	template < typename Ty, typename = typename std::enable_if < is_same<int16_t, Ty>::value || is_same<int32_t, Ty>::value || is_same<int64_t, Ty>::value >::type >
	inline friend OutputHelper & operator<<(OutputHelper &out, Ty x) noexcept {
		out.top = 0;
		if (x < 0) {
			out.putchar('-');
			x = -x;
		}
		do
			out.sta[++out.top] = x % 10 + '0', x /= 10;
		while (x > 0);
		while (out.top)
			out.putchar(out.sta[out.top--]);
		return out;
	}
	template < typename Ty, typename = typename std::enable_if < is_same<uint16_t, Ty>::value || is_same<uint32_t, Ty>::value || is_same<uint64_t, Ty>::value >::type, typename = typename std::enable_if<true>::type >
	inline friend OutputHelper & operator<<(OutputHelper &out, Ty x) noexcept {
		out.top = 0;
		do
			out.sta[++out.top] = x % 10 + '0', x /= 10;
		while (x > 0);
		while (out.top)
			out.putchar(out.sta[out.top--]);
		return out;
	}
} out;
}
#define cin IO::in
#define cout IO::out
