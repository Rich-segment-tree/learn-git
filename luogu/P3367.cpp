//【模板】并查集
#include <bits/stdc++.h>
using namespace std;
#define il inline
#define gc() getchar()
#define pc(x) putchar(x)
il int re() {int s = 0; bool w = 0; char c = gc(); while (!isdigit(c)) {if (c == '-')w = 1; c = gc();} while (isdigit(c))s = (s << 1) + (s << 3) + c - 48, c = gc(); return w ? -s : s;}

const int N = 10010;
int n, m;

struct Union_Find { //并查集
	int fa[N];
	il void init() { //并查集初始化
		for (int i = 1; i <= n; i++)
			fa[i] = i;
		return;
	}
	il int getroot(int x) { //找最大祖先
		return x == fa[x] ? x : fa[x] = getroot(fa[x]);
	}
	il bool merge(int x, int y) { //合并,成功返回1,失败返回0
		x = getroot(x), y = getroot(y);
		if (x == y)
			return 0;
		fa[y] = x;
		return 1;
	}
	il bool query(int x, int y) { //查询是否在统一集合
		return getroot(x) == getroot(y);
	}
} UF;

int main() {
	n = re(), m = re();
	UF.init();
	while (m--) {
		int z = re(), x = re(), y = re();
		if (z == 1)
			UF.merge(x, y);
		else
			UF.query(x, y) ? pc('Y') : pc('N'), pc('\n');
	}
	return 0;
}
