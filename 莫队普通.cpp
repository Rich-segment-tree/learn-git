#include "headers/basic.h"
const int MAXN = 5e4 + 10;
int n, m, blo;
struct Que {
	int l, r, id;
	bool operator < (const Que &oth) const {
		if (l / blo != oth.l / blo) return l < oth.l;
		return (l / blo) & 1 ? r < oth.r : r > oth.r;
		//return r < oth.r;
	}
} a[MAXN];
int c[MAXN];
void Add(int i) {
}
void Del(int i) {
}
int Main() {
	blo = std::sqrt(n);
	for (int i = 1, l = 1, r = 0; i <= m; ++i) {
		while (l > a[i].l) Add(c[--l]);
		while (r < a[i].r) Add(c[++r]);
		while (l < a[i].l) Del(c[l++]);
		while (r > a[i].r) Del(c[r--]);
		// 处理 ans
	}
	return 0;
}
