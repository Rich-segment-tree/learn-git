//[CQOI2006] 简单题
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

//ifstream is("easy.in",ios::in);
//ofstream os("easy.out",ios::out);
//#define cin is
//#define cout os
#define N 1000010
int t[N];
int n, m;
il int lowbit(int x) {
	return x & (~x + 1);
}
il void add(int x, int v) { //将x的位置加上v
	while (x <= n) {
		t[x] ^= v;
		x += lowbit(x);
	}
	return;
}
il int sum(int x) { //1~x的和
	int res = 0;
	while (x) {
		res ^= t[x];
		x -= lowbit(x);
	}
	return res;
}
#define N 1000010
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	cin >> n >> m;
	while (m--) {
		int t, l, r;
		cin >> t >> l;
		if (t == 1) {
			cin >> r;
			add(l, 1), add(r + 1, 1);
		}
		else
			cout << sum(l) % 2 << '\n';
	}
	return 0;
}
