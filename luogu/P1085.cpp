//[NOIP2004 普及组] 不高兴的津津
#include <bits/stdc++.h>
using namespace std;
int a[10], b[10];
int res, ans;
int main() {
	//	ios::sync_with_stdio(0);
	//	cin.tie(0);cout.tie(0);
	for (int i = 1; i <= 7; i++)
		cin >> a[i] >> b[i];
	for (int i = 1; i <= 7; i++) {
		if (a[i] + b[i] > res && a[i] + b[i] > 8) {
			ans = i;
			res = a[i] + b[i];
		}
	}
	cout << ans;
	return 0;
}
