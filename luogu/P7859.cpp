//GEPPETTO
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
const int N = (1 << 20) + 10, M = 410;
int n, m, ans;
int a[M];
int dp[N];
bool check(int x) {
	for (int i = 1; i <= m; ++i)
		if ((x & a[i]) == a[i])
			return 0;
	return 1;
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n >> m;
	for (int i = 1, x, y; i <= m; ++i) {
		cin >> x >> y;
		a[i] = 0;
		set1(a[i], x - 1);
		set1(a[i], y - 1);
	}
	for (int i = 0; i < (1 << n); ++i)
		if (check(i))
			ans++;
	cout << ans;
	return 0;
}
/*
10 10
1 2
2 3
3 4
4 5
5 6
6 7
7 8
8 9
9 10
1 10
*/
