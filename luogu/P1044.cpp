//[NOIP2003 ÆÕ¼°×é] Õ»
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
#define int ll
int cata[20];
int n;
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n;
	cata[1] = 1;
	for (int i = 2; i <= n; ++i)
		cata[i] = cata[i - 1] * (4 * i - 2) / (i + 1);
	cout << cata[n];
	return 0;
}
