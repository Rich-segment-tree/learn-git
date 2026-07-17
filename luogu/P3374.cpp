//【模板】树状数组 1
#include <bits/stdc++.h>
using namespace std;
#define il inline
#define gc() getchar()
#define pc(x) putchar(x)
il int re() {int s = 0; bool w = 0; char c = gc(); while (!isdigit(c)) {if (c == '-')w = 1; c = gc();} while (isdigit(c))s = (s << 1) + (s << 3) + c - 48, c = gc(); return w ? -s : s;}
template<typename T>
il void pr(T x) {if (x < 0)pc('-'), x = -x; if (x > 9)pr(x / 10); pc(x % 10 + 48); return;}

const int N = 500010;
int n, m;
struct Binary_Index_Tree { //树状数组:单点修改,区间查询
	int tree[N];
	il void init() {
		memset(tree, 0, sizeof(tree));
		return;
	}
	il int lowbit(int x) {
		return x & (-x);
	}
	il void add(int x, int v) { //将x的位置加上v
		while (x <= n) {
			tree[x] += v;
			x += lowbit(x);
		}
		return;
	}
	il int sum(int x) { //1~x的和
		int ans = 0;
		while (x) {
			ans += tree[x];
			x -= lowbit(x);
		}
		return ans;
	}
	il int query(int l, int r) { //询问l~r的区间和
		return sum(r) - sum(l - 1);
	}
} BIT;
int main() {
	n = re(), m = re();
	BIT.init();
	for (int i = 1; i <= n; i++) {
		int a = re();
		BIT.add(i, a);
	}
	while (m--) {
		int opt = re(), x = re(), y = re();
		if (opt == 1)
			BIT.add(x, y);
		else
			pr(BIT.query(x, y)), pc('\n');
	}
	return 0;
}
