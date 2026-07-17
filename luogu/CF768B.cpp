//Code For 1
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef string str;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
//ifstream is("one.in",ios::in);
//ofstream os("one.out",ios::out);
//#define cin is
//#define cout os
#define int ll
int n, x, y;
int ans;
void dfs(int k, int l, int r) {
	if (x <= l && r <= y) {
		ans += k;//k可以提供k个1
		return;
	}
	int mid = (l + r) >> 1;
	if (y < mid) {
		dfs(k / 2, l, mid - 1);
		return;
	}
	if (x > mid) {
		dfs(k / 2, mid + 1, r);
		return;
	}
	ans += (k & 1);
	dfs(k / 2, l, mid - 1);
	dfs(k / 2, mid + 1, r);
}
int lowbit(int x) {
	return x & (-x);
}
signed main() {
	cin >> n >> x >> y;
	int tmp = n;
	while (lowbit(tmp) != tmp)
		tmp -= lowbit(tmp);
	//	debug(tmp), cout << '\n';
	dfs(n, 1, tmp * 2 - 1);
	cout << ans;
	return 0;
}
/*
if(pow2(n))占 2n-1位
else -lowbit(x)
*/
