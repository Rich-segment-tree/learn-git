//[CQOI2007] ำเสýว๓บอ
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef double db;
typedef long double ldb;
typedef string str;
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
#define int ll
//#define double ldb
//ifstream is("sum.in",ios::in);
//ofstream os("sum.out",ios::out);
//#define cin is
//#define cout os
int n, k, ans;
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n >> k;
	//	for(int i = 1; i <= )
	for (int l = 1, r; l <= n; l = r + 1) {
		if (l <= k) r = min(k / (k / l), n);
		else r = n;
		ans += (l + r) * (r - l + 1) / 2 * (k / l);
	}
	cout << n * k - ans;
	return 0;
}
