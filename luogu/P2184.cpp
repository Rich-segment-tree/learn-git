//Ì°À·´óÂ½
#define LOCAL
#include <bits/stdc++.h>
using namespace std;
#define il inline
typedef long long ll;
#define mem(a,b) memset(a,b,sizeof(a))
#define rep(i,x,y) for(int i=(x);i<=(y);i++)
#define pre(i,x,y) for(int i=(x);i>=(y);i--)
#define debug(x) cerr<<#x<<'='<<x<<' '
#define sc scanf
#define pr printf
#define int ll

//ifstream is("land.in",ios::in);
//ofstream os("land.out",ios::out);
//#define cin is
//#define cout os

#define N 100010
int n, q;
int l[N], r[N];
il int lowbit(int x) {
	return x & (~x + 1);
}
il void add(int x, int v, int *t) {
	while (x <= n) {
		t[x] += v;
		x += lowbit(x);
	}
	return;
}
il int sum(int x, int *t) {
	int res = 0;
	while (x) {
		res += t[x];
		x -= lowbit(x);
	}
	return res;
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	cin >> n >> q;
	while (q--) {
		int opt, x, y;
		cin >> opt >> x >> y;
		if (opt == 1) {
			add(x, 1, l);
			add(y, 1, r);
		}
		else
			cout << sum(y, l) - sum(x - 1, r) << '\n';
	}
	return 0;
}
/*
5 4
1 1 3
2 2 5
1 2 4
2 3 5
*/
