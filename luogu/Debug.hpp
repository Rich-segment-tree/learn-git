// upd: 2025/11/11

#ifndef Rich_DEBUG

#define Rich_DEBUG
#include <iostream>
#include <vector>

#define DBG(...) do { \
		std::cerr << "[line " << __LINE__ << "]: " << #__VA_ARGS__ << " = "; \
		Rich::dbg(__VA_ARGS__); \
		std::cerr << std::endl; \
	} while (0)
#define DBGARR(x, l, r) do { \
		std::cerr << "[line " << __LINE__ << "]: " << #x << " = "; \
		Rich::dbgarr(x, l, r); \
		std::cerr << endl; \
	} while (0)

namespace Rich {
template<typename Tp> inline void dbg(const Tp &x) { std::cerr << x; }
inline void dbg(const std::string &s) {
	std::cerr << "\"" << s << "\"";
}
template<typename T1, typename T2> inline void dbg(const std::pair<T1, T2> &p) {
	std::cerr << "(";
	dbg(p.ft);
	std::cerr << ", ";
	dbg(p.sd);
	std::cerr << ")";
}
template<typename Tp> inline void dbg(const std::vector<Tp> &v) {
	std::cerr << "[";
	const size_t len = v.size();
	for (size_t i = 0; i < len; ++i) {
		dbg(v[i]);
		if (i != len - 1)
			std::cerr << ", ";
	}
	std::cerr << "]";
}
template<typename Tp> inline void dbgarr(const Tp *a, int l, int r) {
	std::cerr << "[";
	rep(i, l, r) {
		dbg(a[i]);
		if (i != r) std::cerr << ", ";
	}
	std::cerr << "]";
}
inline void dbg() { std::cerr << std::endl; }
template<typename Tp, typename ...Args>
inline void dbg(Tp x, Args ...y) { dbg(x); std::cerr << ", "; dbg(y...); }
} // namespace Rich

#endif // Rich_DEBUG
