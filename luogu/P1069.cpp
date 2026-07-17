//[NOIP2009 ÆÕ¼°×é] Ï¸°û·ÖÁÑ
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef long double ldb;
typedef const int cint;
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
#define int ll
cint N = 3010;
int m1, m2, n;
int cntpofm[10005];
int apofm[10005], top;
int ans = 0x3f3f3f3f;
int cnt;
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n;
	cin >> m1 >> m2;
	while (m1 > 1) {
		for (int i = 2; i <= m1; i++) {
			if (m1 % i == 0) {
				apofm[++top] = i;
				while (m1 % i == 0) cntpofm[i]++, m1 /= i;
			}
		}
	}
	for (int i = 1; i <= top; i++) cntpofm[apofm[i]] *= m2;
	for (int j = 1, num; j <= n; j++) {
		cin >> num;
		for (int i = 1; i <= top; i++) {
			if (num % apofm[i])
				goto finish;
		}
		cnt = 0;
		for (int i = 1; i <= top; i++) {
			int sum = 0;
			while (num % apofm[i] == 0) {
				sum++;
				num /= apofm[i];
			}
			if (sum > cntpofm[apofm[i]]) sum = 0;
			else sum = ceil((ldb)cntpofm[apofm[i]] / sum);
			cnt = max(cnt, sum);
		}
		ans = min(ans, cnt);
finish:
		;
	}
	if (ans == 0x3f3f3f3f) cout << -1;
	else cout << ans;
}
