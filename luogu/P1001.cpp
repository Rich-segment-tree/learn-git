//A+B Problem
#include <cstdio>
using namespace std;
#define ll long long
#define il inline
il int readint() {
	int s = 0, w = 1;
	char ch = getchar();
	while (ch < '0' || ch > '9') {
		if (ch == '-')
			w = -1;
		ch = getchar();
	}
	while (ch >= '0' && ch <= '9') {
		s = s * 10 + ch - '0';
		ch = getchar();
	}
	return s * w;
}
int a, b;
int main() {
	a = readint();
	b = readint();
	printf("%d", a + b);
	return 0;
}
