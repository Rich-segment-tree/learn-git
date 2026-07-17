//小鱼的游泳时间
#include <bits/stdc++.h>
using namespace std;
int a, b, c, d;
int h, m;
int main() {
	cin >> a >> b >> c >> d;
	h = c - a;
	m = d - b;
	if (m < 0)
		h--, m += 60;
	cout << h << ' ' << m;
	return 0;
}
