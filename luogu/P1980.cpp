//[NOIP2013 普及组] 计数问题
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
int n, x;
int ans;
void f(int a) {
	while (a) {
		if (a % 10 == x)
			++ans;
		a /= 10;
	}
}
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n >> x;
	for (int i = 1; i <= n; ++i)
		f(i);
	cout << ans;
	return 0;
}
