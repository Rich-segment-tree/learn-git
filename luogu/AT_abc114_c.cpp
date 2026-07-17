//[ABC114C] 755
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define il inline
il ll read_ll() {ll s = 0, w = 1; char c = getchar(); while (c < '0' || c > '9') {if (c == '-')w = -1; c = getchar();} while (c >= '0' && c <= '9') {s = (s << 1) + (s << 3) + c - 48; c = getchar();} return s * w;}
il void print_ll(ll x) {if (x < 0) {putchar('-'); x = -x;} if (x >= 10)print_ll(x / 10); putchar(x % 10 + 48);}
ll n, sum;
il bool check(ll x) {
	bool f3 = 0, f5 = 0, f7 = 0;
	while (x) {
		if (x % 10 == 3)f3 = 1;
		if (x % 10 == 5)f5 = 1;
		if (x % 10 == 7)f7 = 1;
		x /= 10;
	}
	return f3 && f5 && f7;
}
il void dfs(ll now) {
	if (now <= n && check(now))sum++;
	if (now > n)return;
	dfs(now * 10 + 3);
	dfs(now * 10 + 5);
	dfs(now * 10 + 7);
}
int main() {
	n = read_ll();
	dfs(0);
	print_ll(sum);
	return 0;
}
