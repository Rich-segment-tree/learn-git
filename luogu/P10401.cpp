//¡¸XSOI-R1¡¹Çø¼ä²Ù×÷
#include <bits/stdc++.h>
using namespace std;
#define il inline
typedef long long ll;
#define int ll
#define gc() getchar()
#define pc(x) putchar(x)
il ll re() {ll s = 0; bool w = 0; char c = gc(); while (!isdigit(c)) {if (c == '-')w = 1; c = gc();} while (isdigit(c))s = (s << 1) + (s << 3) + c - 48, c = gc(); return w ? -s : s;}
template<typename T>
il void pr(T x) {if (x < 0)pc('-'), x = -x; if (x > 9)pr(x / 10); pc(x % 10 + 48); return;}

const ll N = 10010;
ll n, q;
ll a[N];
ll ans[1000010];
ll sum, tmp[N];
struct ask {
	ll l, r, id;
} as[1000010];
il bool cmp(ask a, ask b) {
	return a.l == b.l ? a.r < b.r : a.l < b.l;
}
signed main() {
	n = re(), q = re();
	for (int i = 1; i <= n; i++)
		a[i] = re();
	for (int i = 1; i <= q; i++)
		as[i].l = re(), as[i].r = re(), as[i].id = i;
	sort(as + 1, as + q + 1, cmp);
	for (int i = 1; i <= q; i++) {
		if (as[i].l != as[i - 1].l) {
			sum = 0;
			tmp[as[i].l - 1] = 0;
			for (int j = as[i].l; j <= n; j++) {
				sum += a[j];
				tmp[j] = tmp[j - 1] ^ sum;
			}
		}
		ans[as[i].id] = tmp[as[i].r];
	}
	for (int i = 1; i <= q; i++)
		pr(ans[i]), pc('\n');
	return 0;
}
