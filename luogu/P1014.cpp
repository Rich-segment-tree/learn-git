//[NOIP1999 普及组] Cantor 表
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
int n, k = 1;
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n;
	while (n > k) {
		n -= k;
		++k;
	}
	if (k % 2 == 0)
		cout << n << '/' << k + 1 - n;
	else
		cout << k + 1 - n << '/' << n;
	return 0;
}
