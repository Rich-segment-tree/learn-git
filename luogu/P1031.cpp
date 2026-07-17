//[NOIP2002 提高组] 均分纸牌
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define il inline
il ll r() {ll s = 0, w = 1; char c = getchar(); while (c < '0' || c > '9') {if (c == '-')w = -1; c = getchar();} while (c >= '0' && c <= '9') {s = (s << 1) + (s << 3) + c - 48; c = getchar();} return s * w;}
il void p(ll x) {if (x < 0) {putchar('-'); x = -x;} if (x >= 10)p(x / 10); putchar(x % 10 + 48);}
ll n;
ll a[110], sum, num;
int main() {
	n = r();
	for (ll i = 1; i <= n; i++)
		a[i] = r(), sum += a[i];
	sum /= n;
	for (ll i = 1; i <= n; i++) {
		if (a[i] == sum)continue;
		if (a[i] > sum)
			a[i + 1] += (a[i] - sum), a[i] = sum;
		if (a[i] < sum)
			a[i + 1] -= (sum - a[i]), a[i] = sum;
		num++;
	}
	p(num);
	return 0;
}
