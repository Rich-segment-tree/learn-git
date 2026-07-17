//「KDOI-06-J」ION 比赛
#include <cstdio>
#include <string>
#include <cstring>
using namespace std;
#define ll long long
#define il inline
const ll N = 10;
ll n, t, a[N], b[N], sum;
il ll read_ll() {ll s = 0, w = 1; char c = getchar(); while (c < '0' || c > '9') {if (c == '-')w = -1; c = getchar();} while (c >= '0' && c <= '9') {s = (s << 1) + (s << 3) + c - 48; c = getchar();} return s * w;}
il void print_ll(ll x) {if (x < 0) {putchar('-'); x = -x;} if (x >= 10)print_ll(x / 10); putchar(x % 10 + 48);}
il void print_str(string x) {int l = x.length(), i = 0; for (; i < l; i++)putchar(x[i]);}
int main() {
	n = read_ll();
	for (ll i = 1; i <= n; i++) {
		a[i] = read_ll(), b[i] = read_ll();
		sum += ((100 / a[i]) * b[i]);
	}
	t = read_ll();
	if (sum >= t) {
		print_str("Already Au.");
		return 0;
	}
	for (ll i = 1; i <= n; i++) {
		if (a[i] == b[i]) {
			print_str("NaN\n");
			continue;
		}
		ll p = sum, cnt = 0;
		while (p < t && b[i] + cnt <= a[i]) {
			cnt++;
			p += (100 / a[i]);
		}
		if (b[i] + cnt == a[i] + 1)
			print_str("NaN\n");
		else
			print_ll(cnt), putchar('\n');
	}
	return 0;
}
