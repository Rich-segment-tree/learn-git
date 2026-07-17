//P4697
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef double db;
typedef long double ldb;
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
//#define int ll
//#define double ldb
const int N = 200010;
double r[N], x[N];
int n;
int stk[N];
int top;
signed main() {
	scanf("%d", &n);
	for (int i = 1; i <= n; ++i)
		scanf("%lf%lf", &x[i], &r[i]);
	for (int i = 1; i <= n; ++i) {
		while (top > 0) {
			int j = stk[top];
			double now = (x[i] - x[j]) / 4.0 / r[j] * (x[i] - x[j]);
			r[i] = now < r[i] ? now : r[i];
			if (r[i] <= r[j])
				break;
			else
				--top;
		}
		stk[++top] = i;
		printf("%.6lf\n", r[i]);
	}
	return 0;
}
