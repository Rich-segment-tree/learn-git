//求数列所有后缀最大值的位置
#include <bits/stdc++.h>
using namespace std;
#define il inline
#define ull unsigned long long
#define ll long long
const ll Z = 100000000;
char buf[Z], *p1 = buf, *p2 = buf, obuf[Z], *p3 = obuf;
#define getchar() p1==p2&&(p2=(p1=buf)+fread(buf,1,Z,stdin),p1==p2)?EOF:*p1++
#define putchar(x) (p3-obuf<Z)?(*p3++=x):(fwrite(obuf,p3-obuf,1,stdout),p3=obuf,*p3++=x)
il ull read_ull() {ull s = 0; char c = getchar(); while (c < '0' || c > '9')c = getchar(); while (c >= '0' && c <= '9') {s = (s << 1) + (s << 3) + c - 48; c = getchar();} return s;}
il void print_ull(ull x) {if (x >= 10)print_ull(x / 10); putchar(x % 10 + 48);}
const ull N = 1000010;
ull n;
struct point {
	ull num, address;
};
stack<point> stk;
ull ans;
int main() {
	n = read_ull();
	for (ull i = 1; i <= n; i++) {
		point x;
		x.num = read_ull(),
		x.address = i;
		ans ^= x.address;
		while (!stk.empty() && stk.top().num <= x.num) {
			ans ^= stk.top().address;
			stk.pop();
		}
		stk.push(x);
		print_ull(ans);
		putchar('\n');
	}
	fwrite(obuf, p3 - obuf, 1, stdout);
	return 0;
}
