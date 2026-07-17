//[NOIP1998 普及组] 阶乘之和
#include <cstdio>
using namespace std;
#define il inline
int n;
int jc[51][101], sum[201];
il int read_int() {
	int s = 0, w = 1; char ch = getchar();
	while (ch < '0' || ch > '9') {if (ch == '-')w = -1; ch = getchar();}
	while (ch >= '0' && ch <= '9') {s = (s << 1) + (s << 3) + ch - 48; ch = getchar();}
	return s * w;
}
il void print_int(int x) {
	if (x < 0) {putchar('-'); x = -x;}
	if (x >= 10)print_int(x / 10);
	putchar(x % 10 + 48);
}
il void gjcheng(int m, int n) {
	for (int i = 1; i <= 101; i++) {
		jc[n][i] += jc[m][i] * n;
		if (jc[n][i] >= 10) {
			int temp = jc[n][i] / 10;
			jc[n][i + 1] += temp;
			jc[n][i] %= 10;
		}
	}
	for (int i = 1; i <= 101; i++) {
		sum[i] += jc[n][i];
		if (sum[i] >= 10) {
			int temp = sum[i] / 10;
			sum[i + 1] += temp;
			sum[i] %= 10;
		}
	}
}
int main() {
	n = read_int();
	if (n == 1) {
		print_int(1);
		return 0;
	}
	jc[1][1] = 1;
	sum[1] = 1;
	for (int i = 2; i <= n; i++)
		gjcheng(i - 1, i);
	for (int i = 1; i <= 200; i++) {
		if (sum[i] >= 10) {
			int temp = sum[i] / 10;
			sum[i + 1] += temp;
			sum[i] %= 10;
		}
	}
	bool flag = 0;
	for (int i = 200; i >= 1; i--) {
		if (flag) {
			print_int(sum[i]);
			continue;
		}
		if (sum[i] != 0) {
			flag = 1;
			print_int(sum[i]);
		}
	}
	//	putchar('\n');
	//	for(int i=1;i<=n;i++)
	//	{
	//	print_int(i);
	//	putchar(' ');
	//	bool flag1=0;
	//	for(int j=100;j>=1;j--)
	//	{
	//	if(flag1)
	//	{
	//	print_int(jc[i][j]);
	//	continue;
	//	}
	//	if(jc[i][j]!=0)
	//	{
	//	flag1=1;
	//	print_int(jc[i][j]);
	//	}
	//	}
	//	putchar('\n');
	//	}
	return 0;
}
