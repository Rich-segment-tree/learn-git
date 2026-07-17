//[NOIP2005 ÆÕ¼°×é] ÌÕÌÕÕªÆ»¹û
#include <bits/stdc++.h>
using namespace std;
int a[15];
int h, ans;
int main() {
	//	ios::sync_with_stdio(0);
	//	cin.tie(0);cout.tie(0);
	for (int i = 1; i <= 10; i++)
		cin >> a[i];
	cin >> h;
	for (int i = 1; i <= 10; i++)
		ans += (h + 30 >= a[i]);
	cout << ans;
	return 0;
}
