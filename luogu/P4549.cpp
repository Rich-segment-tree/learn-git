//°æƒ£∞Â°ø≈· Ò∂®¿Ì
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
//#define int ll
//#define double ldb
int n, ans, x;
int gcd(int a, int b) {
	return b ? gcd(b, a % b) : a;
}
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n;
	for (int i = 1; i <= n; ++i) {
		cin >> x;
		x = abs(x);
		ans = gcd(ans, x);
	}
	cout << ans;
	return 0;
}

