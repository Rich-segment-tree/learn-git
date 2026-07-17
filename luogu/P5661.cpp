//[CSP-J 2019] 公交换乘
#include <cstdio>
using namespace std;
#define ll long long
#define il inline
ll n, cost;
const ll MAXN = 100010;
struct ticket {
	ll cantime, price;
	bool used = 0;
} q[MAXN];
ll head, tail;
il ll read_ll() {ll s = 0, w = 1; char c = getchar(); while (c < '0' || c > '9') {if (c == '-')w = -1; c = getchar();} while (c >= '0' && c <= '9') {s = (s << 1) + (s << 3) + c - 48; c = getchar();} return s * w;}
il void print_ll(ll x) {if (x < 0) {putchar('-'); x = -x;} if (x >= 10)print_ll(x / 10); putchar(x % 10 + 48);}
int main() {
	n = read_ll();
	for (ll i = 1, opt, price, time; i <= n; i++) {
		opt = read_ll(), price = read_ll(), time = read_ll();
		if (opt == 0) {
			cost += price;
			q[tail].cantime = time + 45;
			q[tail].price = price;
			tail++;
		}
		else {
			while (head < tail && q[head].cantime < time)
				head++;
			bool find = 0;
			for (ll j = head; j < tail; j++)
				if (q[j].price >= price && q[j].used == 0) {
					q[j].used = 1, find = 1;
					break;
				}
			if (!find)
				cost += price;
		}
	}
	print_ll(cost);
	return 0;
}
