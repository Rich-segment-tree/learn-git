//[AHOI2005] 约数研究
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
//ifstream is("res.in",ios::in);
//ofstream os("res.out",ios::out);
//#define cin is
//#define cout os
const int N = 1000010;
int n, ans;
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n;
	for (int l = 1, r = 0; l <= n; l = r + 1) {
		r = n / l ? min(n / (n / l), n) : n;
		ans += (r - l + 1) * (n / l);
	}
	cout << ans;
	return 0;
}
