//[NOIP2002 普及组] 选数
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
const int N = 30;
bool is_prime(int a) {
	if (a == 1 || a == 0) return 0;
	for (int i = 2; i * i <= a; ++i)
		if (a % i == 0)
			return 0;
	return 1;
}
int n, k, a[N], ans;
bool f[N];
int sum;
void solve(int already, int now) {
	for (int i = now; i <= n; ++i) {
		if (!f[i]) {
			f[i] = 1;
			sum += a[i];
			if (already == k) {
				if (is_prime(sum))
					++ans;
			}
			else solve(already + 1, i + 1);
			sum -= a[i];
			f[i] = 0;
		}
	}
}
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n >> k;
	for (int i = 1; i <= n; ++i)
		cin >> a[i];
	solve(1, 1);
	cout << ans;
	return 0;
}
