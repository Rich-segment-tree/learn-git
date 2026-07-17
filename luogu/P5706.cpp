//【深基2.例8】再分肥宅水
#include <bits/stdc++.h>
using namespace std;
double t;
int n;
double ans;
int main() {
	cin >> t >> n;
	ans = t / (1.0 * n);
	cout << fixed << setprecision(3) << ans << endl << (n << 1);
	return 0;
}
