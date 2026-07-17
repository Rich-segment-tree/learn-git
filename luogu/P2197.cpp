//¡¾Ä£°å¡¿Nim ÓÎÏ·
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
//#define int ll
//#define double ldb
int t, n, x;
int main() {
	cin >> t;
	while (t--) {
		cin >> n;
		int ans = 0;
		for (int i = 1; i <= n; ++i) {
			cin >> x;
			ans ^= x;
		}
		if (ans == 0) cout << "No\n";
		else cout << "Yes\n";
	}
	return 0;
}
