//【XR-4】歌唱比赛
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define il inline
il string read_str() {char a = getchar(); string c = ""; while (a == ' ' || a == '\n' || a == '\t' || a == '\r')a = getchar(); while (a != ' ' && a != '\n' && a != '\t' && a != '\r') {c += a; a = getchar();} return c;}
il void print_ll(ll x) {if (x < 0) {putchar('-'); x = -x;} if (x >= 10)print_ll(x / 10); putchar(x % 10 + 48);}
const ll N = 1000010;
ll x[N], y[N];
string s;
il bool check() {
	bool flag = 0;
	ll len = s.size();
	for (ll i = 0; i < len; i++) {
		if (s[i] == 'Z')flag = 1;
		if (s[i] != 'Z' && flag)return 1;
	}
	return 0;
}
int main() {
	s = read_str();
	if (check()) {
		print_ll(-1);
		return 0;
	}
	ll len = s.size();
	for (ll i = 0; i < len; i++) {
		if (s[i] == 'X')x[i] = 1, y[i] = 0;
		if (s[i] == 'Y')x[i] = 0, y[i] = 1;
		if (s[i] == 'Z')x[i] = 0, y[i] = 0;
	}
	for (ll i = 0; i < len; i++)
		print_ll(x[i]);
	putchar('\n');
	for (ll i = 0; i < len; i++)
		print_ll(y[i]);
	return 0;
}
