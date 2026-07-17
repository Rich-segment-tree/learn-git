#ifndef Rich_DSU
#define Rich_DSU

namespace Rich {
template<const int N>
class DSU {
  private:
	int fa[N], siz[N];
	int Find(int x) { return (x == fa[x] ? x : fa[x] = Find(fa[x])); }
  public:
	DSU() { Clear(); }
	void Clear(int n = N - 1) { for (int i = 0; i <= n; ++i) fa[i] = i, siz[i] = 1; }
	int operator[](int x) { return Find(x); }
	bool Merge(int x, int y) {
		if (x == y) return false;
		x = Find(x), y = Find(y);
		if (x == y) return false;
		if (siz[x] < siz[y]) { auto t = x; x = y; y = t; }
		fa[y] = x;
		siz[x] += siz[y];
		return true;
	}
	bool Query(int x, int y) { return Find(x) == Find(y); }
	int Size(int x) { return siz[Find(x)]; }
	int Root(int x) { return Find(x); }
};
} // namespace Rich

#endif // Rich_DSU
