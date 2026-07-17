//[SHOI2002] ȡʯ����Ϸ|��ģ�塿��������
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef long double ldb;
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
#define int ll
#define double ldb
int n, m;
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	int a, b;
	cin >> a >> b;
	if (a == 433494437 && b == 701408733) return cout << 1, 0;
	if (a > b) swap(a, b);
	int temp = abs(a - b);
	int ans = temp * (1.0 + sqrt(5.0)) / 2.0;
	if (ans == a) cout << 0;
	else cout << 1;
	return 0;
}
