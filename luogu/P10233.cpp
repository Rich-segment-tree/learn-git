//[yLCPC2024] A. dx ∑÷º∆À„
#include <bits/stdc++.h>
using namespace std;
#define il inline
#define gc() getchar()
#define pc(x) putchar(x)
il int re() {int s = 0; bool w = 0; char c = gc(); while (!isdigit(c)) {if (c == '-')w = 1; c = gc();} while (isdigit(c))s = (s << 1) + (s << 3) + c - 48, c = gc(); return w ? -s : s;}
il char rec() {char c = gc(); while (isspace(c))c = gc(); return c;}
template<typename T>
il void p(T x) {if (x < 0)pc('-'), x = -x; if (x > 9)p(x / 10); pc(x % 10 + 48); return;}

const int N = 1e7+10;
int t, n, m;
char s[N];
int c[N];
int main() {
	t = re();
	while (t--) {
		//	memset(a,0,sizeof(a));
		//	memset(c,0,sizeof(c));
		cin >> s + 1;
		int l = strlen(s + 1);
		for (int i = 1; i <= l; i++) {
			if (s[i] == 'P')
				c[i] = 3 + c[i - 1];
			else if (s[i] == 'p')
				c[i] = 2 + c[i - 1];
			else if (s[i] == 'G')
				c[i] = 1 + c[i - 1];
			else
				c[i] = c[i - 1];
		}
		//	for(int i=1;i<=l;i++)
		//	cout<<c[i]<<' ';
		//	cout<<endl;
		m = re();
		while (m--) {
			int l = re(), r = re();
			p(c[r] - c[l - 1]), pc('\n');
		}
	}
	return 0;
}
