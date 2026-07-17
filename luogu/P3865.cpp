//【模板】ST 表
#include <bits/stdc++.h>
using namespace std;
#define il inline
#define gc() getchar()
#define pc(x) putchar(x)
il int re() {int s = 0; bool w = 0; char c = gc(); while (!isdigit(c)) {if (c == '-')w = 1; c = gc();} while (isdigit(c))s = (s << 1) + (s << 3) + c - 48, c = gc(); return w ? -s : s;}
template<typename T>
il void p(T x) {if (x < 0)pc('-'), x = -x; if (x > 9)p(x / 10); pc(x % 10 + 48); return;}

const int N = 100010;
int n, m;
struct ST_biao { //ST表
	int ST[N][20];//ST表
	//ST[i][j]表示以i为起点,(2^i)-1为长度的区间最大值
	int Log2[N];//减小log带来的常数
	il void init() {
		memset(Log2, 0, sizeof(Log2));
		memset(ST, 0, sizeof(ST));
		for (int i = 2; i < N; i++)
			Log2[i] = Log2[i >> 1] + 1;
		return;
	}
	il void work() {
		for (int i = 1; i <= 20; i++) //先枚举区间长度
			for (int j = 1; j + ((1 << i) -1) <= n; j++)
				ST[j][i] = max(ST[j][i - 1], ST[j + (1 << (i - 1))][i - 1]);
		return;
	}
	il int query(int l, int r) {
		int s = Log2[r - l + 1];
		return max(ST[l][s], ST[r - (1 << s) +1][s]);
	}
} STB;
int main() {
	n = re(), m = re(); //个数和询问次数
	//先预处理
	STB.init();
	for (int i = 1; i <= n; i++)
		STB.ST[i][0] = re();
	STB.work();
	while (m--) {
		int l = re(), r = re();
		cout << STB.query(l, r); pc('\n'); //输出l~r区间最大值
	}
	return 0;
}
