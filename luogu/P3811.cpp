//��ģ�塿ģ�����µĳ˷���Ԫ
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define il inline
ll n, p;
ll inv[3000010];
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n >> p;
	inv[1] = 1;
	cout << 1 << '\n';
	for (int i = 2; i <= n; ++i) {
		inv[i] = (p - p / i) * inv[p % i] % p;
		cout << inv[i] << '\n';
	}
	return 0;
}
