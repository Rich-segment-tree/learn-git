//「KDOI-06-J」翻转与反转
#include <cstdio>
using namespace std;
#define ll long long
#define il inline
const ll N = 2000010;
ll n;
char s[N], ans[N];
il char read_char() {char c = getchar(); while (c == ' ' || c == '\n' || c == '\t' || c == '\r')c = getchar(); return c;}
il ll read_ll() {ll s = 0, w = 1; char c = getchar(); while (c < '0' || c > '9') {if (c == '-')w = -1; c = getchar();} while (c >= '0' && c <= '9') {s = (s << 1) + (s << 3) + c - 48; c = getchar();} return s * w;}
int main() {
	n = read_ll();
	for (ll i = 1; i <= n; i++)
		s[i] = read_char();
	for (ll i = 1; i <= n; i++) {
		ll sum = 0, num = n - i + 1;
		if (num % 2 == 0) {
			sum = num / 2;
			ans[i + sum] = s[i];
		}
		else {
			num--;
			sum += num / 2 * i;
			sum -= (num / 2 + 1) * (i - 1);
			if (s[i] == '0')
				ans[i + sum] = '1';
			else
				ans[i + sum] = '0';
		}
	}
	for (ll i = 1; i <= n; i++)
		putchar(ans[i]), putchar(' ');
	return 0;
}
