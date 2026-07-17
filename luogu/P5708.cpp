//【深基2.习2】三角形面积
#include <bits/stdc++.h>
using namespace std;
double a, b, c, p, ans;
int main() {
	cin >> a >> b >> c;
	p = (a + b + c) / 2.0;
	ans = sqrt(p * (p - a) * (p - b) * (p - c));
	cout << fixed << setprecision(1) << ans;
	return 0;
}
