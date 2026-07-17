//图像变换
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define il inline
il char rc() {char c = getchar(); while (c == ' ' || c == '\n' || c == '\r' || c == '\t')c = getchar(); return c;}
il void ps(string x) {ll l = x.length(), i = 0; for (; i < l; i++)putchar(x[i]);}
char a[4][4], b[4][4], c[4][4];
il bool same() {
	for (ll i = 1; i <= 3; i++)
		for (ll j = 1; j <= 3; j++)
			if (a[i][j] != b[i][j])
				return 0;
	return 1;
}
il void B() {
	for (ll i = 1; i <= 3; i++)
		for (ll j = 1; j <= 3; j++) {
			ll x = j, y = 3 - i + 1;
			c[i][j] = a[x][y];
		}
	for (ll i = 1; i <= 3; i++)
		for (ll j = 1; j <= 3; j++)
			a[i][j] = c[i][j];
}
il void A() {B(); B(); B();}
il void C() {
	for (ll i = 1; i <= 3; i++)
		swap(a[i][1], a[i][3]);
}
il void D() {C(); B(); B();}
int main() {
	for (ll i = 1; i <= 3; i++)
		for (ll j = 1; j <= 3; j++)
			a[i][j] = rc();
	for (ll i = 1; i <= 3; i++)
		for (ll j = 1; j <= 3; j++)
			b[i][j] = rc();
	if (same()) {ps("AB"); return 0;}
	A();
	if (same()) {ps("A"); return 0;}
	B(); B();
	if (same()) {ps("B"); return 0;}
	A(); C();
	if (same()) {ps("C"); return 0;}
	C(); D();
	if (same()) {ps("D"); return 0;}
	D(); B(); B();
	if (same()) {ps("AA"); return 0;}
	B(); B(); A(); C();
	if (same()) {ps("AC"); return 0;}
	C(); B(); B(); C();
	if (same()) {ps("BC"); return 0;}
	ps("Poland cannot into space!!!");
	return 0;
}
