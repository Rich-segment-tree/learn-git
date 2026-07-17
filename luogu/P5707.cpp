//【深基2.例12】上学迟到
#include <bits/stdc++.h>
using namespace std;
int s, v, t;
int h = 8, m;
int main() {
	cin >> s >> v;
	t = s % v ? s / v + 1 : s / v;
	t += 10;
	h -= (t / 60);
	m -= (t % 60);
	if (m < 0)
		h--, m += 60;
	if (h < 0)
		h += 24;
	if (h < 10)
		cout << 0;
	cout << h << ":";
	if (m < 10)
		cout << 0;
	cout << m;
	return 0;
}
