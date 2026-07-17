//[NOIP2002 普及组] 级数求和
#include <bits/stdc++.h>
using namespace std;
int k, n;
long double sum;
int main() {
	//	ios::sync_with_stdio(0);
	//	cin.tie(0);cout.tie(0);
	cin >> k;
	while (1) {
		n++;
		sum += 1.0 / n;
		if (sum > k) break;
	}
	cout << n;
	return 0;
}
