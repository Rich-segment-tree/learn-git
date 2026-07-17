//´óÏóºÈË®
#include <bits/stdc++.h>
using namespace std;
int h, r;
double v;
const double PI = 3.14;
int ans;
int main() {
	cin >> h >> r;
	v = PI * r * r * h;
	ans = 20000 / v + 1;
	cout << ans;
	return 0;
}
