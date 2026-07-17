//¡¸CMOI R1¡¹Bismuth / Linear Sieve
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define il inline
#define mem(a, b) memset(a, b, sizeof a)
#define debug(x) cerr << #x << '=' << x << ' '
int main() {
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	ll n;
	cin >> n;
	if (n == 1)
		return cout << "0 0", 0;
	cout << (n + 1) / 2 << ' '
	     << (n / 4) + (n / 18) + (n / 150) + (n / 1470)
	     + (n / 5670) + (n / 76230) + (n / 1171170) + (n / 1351350) + (n / 26036010)
	     + (n / 552882330) + (n / 611080470) + (n / 15393408030) + (n / 83659826250) + (n / 271057837050) + (n / 8442949665150) +
	     (n / 279781883731350) + (n / 297832327843050) + (n / 315882771954750) + (n / 12355528994458650) + (n / 13023395426591550) + (n / 561341736207702450);
	return 0;
}
/*
3521925580
*/
