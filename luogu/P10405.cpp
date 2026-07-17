//Queue
#include <bits/stdc++.h>
using namespace std;
#define il inline
typedef long long ll;
#define gc() getchar()
#define pc(x) putchar(x)
il ll re() {ll s = 0; bool w = 0; char c = gc(); while (!isdigit(c)) {if (c == '-')w = 1; c = gc();} while (isdigit(c))s = (s << 1) + (s << 3) + c - 48, c = gc(); return w ? -s : s;}
template<typename T>
il void pr(T x) {if (x < 0)pc('-'), x = -x; if (x > 9)pr(x / 10); pc(x % 10 + 48); return;}

ll t, n;
int main() {
	t = re();
	while (t--) {
		n = re();
		if (n == 2 || n == 1)
			pc('1');
		else if (n == 3)
			pc('2');
		else if ((n & 3) == 0)
			pc('0');
		else if ((n & 3) == 1)
			pr(n);
		else if ((n & 3) == 2)
			pr(n - 2);
		else if ((n & 3) == 3)
			pc('3');
		pc('\n');
	}
	return 0;
}
