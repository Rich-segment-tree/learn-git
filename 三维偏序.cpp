//【模板】三维偏序（陌上花开）
#include "headers/basic.h"
#define rep(i, a, b) for (auto i = (a), _end_ = (b); (i <= _end_); ++i)
using std::cin; using std::cout;
const int MAXN = 1e5 + 10, MAXK = 2e5 + 10;
int n, k;
class BIT {
	// 作用：维护第三维 c 的前缀和。
	// 在 CDQ 过程中，左区间的点按 c 值加入树状数组，右区间的点查询 ≤c 的累积数量。
	int t[MAXK];
	int LowBit(int x) { return x & (-x); }
  public:
	void Add(int p, int v) {
		for (; p <= MAXK - 10; p += LowBit(p))
			t[p] += v;
	}
	int Sum(int p) {
		int res = 0;
		for (; p; p -= LowBit(p)) res += t[p];
		return res;
	}
} T;
struct Node {
	int a, b, c;
	int ans, cnt; // ans: 答案计数, cnt: 相同元素的个数
	bool operator == (const Node &oth) const {
		return a == oth.a && b == oth.b && c == oth.c;
	}
} a[MAXN], b[MAXN]; // b[] 是原始读入数组，a[] 是去重后参与 CDQ 的数组。
int cnt;
void CDQ(int l, int r) {
	if (l == r) return;
	int mid = (l + r) >> 1;
	CDQ(l, mid), CDQ(mid + 1, r);
	auto cmp = [&](Node & x, Node & y) -> bool {
		return x.b != y.b ? x.b < y.b : x.c < y.c;
	};
	std::sort(a + l, a + mid + 1, cmp);
	std::sort(a + mid + 1, a + r + 1, cmp);
	int i = l;
	for (int j = mid + 1; j <= r; ++j) {
		while (i <= mid && a[i].b <= a[j].b)
			T.Add(a[i].c, a[i].cnt), ++i;
		a[j].ans += T.Sum(a[j].c);
	}
	--i; // i 指向的是合法的后一个
	// 不敢 memset 一次 O(n)，如果用了好好写的 CDQ 不就成 O(n^2) 了吗
	rep(k, l, i) T.Add(a[k].c, -a[k].cnt);
}
int tong[MAXN];
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> k;
	rep(i, 1, n) cin >> b[i].a >> b[i].b >> b[i].c;
	std::sort(b + 1, b + n + 1, [&](Node & x, Node & y) {
		if (x.a != y.a) return x.a < y.a;
		if (x.b != y.b) return x.b < y.b;
		return x.c < y.c;
	}); // 对 a b c 严格排序，不能出现 x < y 和 y < x 同时成立的情况
	int w = 0;
	rep(i, 1, n) { // 去重并记录相同的个数。
		++w;
		if (i < n && b[i] == b[i + 1]) continue;
		a[++cnt] = b[i];
		a[cnt].cnt = w;
		w = 0;
	}
	CDQ(1, cnt); // 只能维护严格小于
	rep(i, 1, cnt)
	tong[a[i].ans + a[i].cnt - 1] += a[i].cnt; // 相同数字间还可以贡献，有 a[i].cnt 个相同的
	rep(i, 0, n - 1) cout << tong[i] << '\n';
	return 0;
}
