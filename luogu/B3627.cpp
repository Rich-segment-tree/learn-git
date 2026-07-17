//立方根
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define il inline
il ll r() {ll s = 0, w = 1; char c = getchar(); while (c < '0' || c > '9') {if (c == '-')w = -1; c = getchar();} while (c >= '0' && c <= '9') {s = (s << 1) + (s << 3) + c - 48; c = getchar();} return s * w;}
il void p(ll x) {if (x < 0) {putchar('-'); x = -x;} if (x >= 10)p(x / 10); putchar(x % 10 + 48);}
ll pow3[100010];
ll n;
int main() {
	for (ll i = 1; i <= 100000; i++)
		pow3[i] = pow(i, 3);
	n = r();
	p(upper_bound(pow3 + 1, pow3 + 100001, n) - pow3 - 1);
	return 0;
}
/*
//立方根
#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define il inline
il ll r(){ll s=0,w=1;char c=getchar();while(c<'0'||c>'9'){if(c=='-')w=-1;c=getchar();}while(c>='0'&&c<='9'){s=(s<<1)+(s<<3)+c-48;c=getchar();}return s*w;}
il void p(ll x){if(x<0){putchar('-');x=-x;}if(x>=10)p(x/10);putchar(x%10+48);}
il char rch(){char c=getchar();while(c==' '||c=='\n'||c=='\t'||c=='\r')c=getchar();return c;}
il void ps(string x){ll l=x.length(),i=0;for(;i<l;i++)putchar(x[i]);}
double eps=0.000001;
ll n;
int main()
{
	n=r();
	double l=1.0,r=100000.0;
	while(fabs(r-l)>eps&&l<r)
	{
		double mid=(l+r)/2.0;
		if(mid*mid*mid*1.0>n*1.0)r=mid;
		else l=mid;
	}
	p((ll)(r));
	return 0;
}
*/
