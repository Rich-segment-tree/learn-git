//[NOIP2005 普及组] 校门外的树
#include <bits/stdc++.h>
using namespace std;
int l, m;
bool a[10010];
int ans;
int main() {
	//	ios::sync_with_stdio(0);
	//	cin.tie(0);cout.tie(0);
	cin >> l >> m;
	ans = l + 1;
	for (int i = 0; i <= l; i++)
		a[i] = 1;
	for (int i = 1; i <= m; i++) {
		int u, v;
		cin >> u >> v;
		for (int j = u; j <= v; j++)
			if (a[j]) {
				a[j] = 0;
				ans--;
			}
	}
	cout << ans;
	return 0;
}
