//Salazar Slytherin's Locket
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
#define bin(i) (1 << (i))//生成一个只有第i位为1，其余位为0的数(2^(i+1))
#define set0(x, i) (x) &= (~bin(i))//将第i位设置为0
#define set1(x, i) (x) |= bin(i)//将第i位设置为1
#define check1(x) (x) & ((x) >> 1)//检查是否有相邻的1
#define int ll
int q, b, x, y;
int a[100], dp[15][100][2000];
int dfs(int pos, int state, int lead, int limit) {
	if (pos == 0) return !state;
	if (!lead && !limit && dp[b][pos][state] != -1)
		return dp[b][pos][state];
	int up = limit ? a[pos] : (b - 1), ret = 0;
	for (int i = 0; i <= up; ++i)
		ret += dfs(pos - 1, (lead && !i) ? 0 : (state ^ (1 << i)), lead && !i, limit && i == up);
	return (!lead && !limit) ? dp[b][pos][state] = ret : ret;
}
int calc(int x) {
	int len = 0;
	while (x) a[++len] = x % b, x /= b;
	return dfs(len, 0, 1, 1);
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> q;
	mem(dp, -1);
	while (q--) {
		cin >> b >> x >> y;
		cout << calc(y) - calc(x - 1) << '\n';
	}
	return 0;
}
