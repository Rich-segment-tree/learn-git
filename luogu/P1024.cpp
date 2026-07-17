//[NOIP2001 提高组] 一元三次方程求解
#include <cstdio>
using namespace std;
#define ll long long
#define il inline
double a, b, c, d;
int num;
double hanshu(double x) {
	return a * x * x * x + b * x * x + c * x + d;
}
int main() {
	scanf("%lf%lf%lf%lf", &a, &b, &c, &d);
	for (double i = -100.00; i <= 100.00; i += 0.001) {
		double l = i, r = i + 0.001;
		if (hanshu(l) * hanshu(r) < 0)
			printf("%.2f ", l), num++;
		if (num == 3) break;
	}
	return 0;
}
