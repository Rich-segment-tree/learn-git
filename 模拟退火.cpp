//[JSOI2004] 平衡点 / 吊打XXX
#include "headers/basic.h"
const int MAXN = 1e3 + 10;
struct Node {
	db x, y, w;
} ob[MAXN];
int n;
db ansx, ansy, answ;
db Energy(db x, db y) {
	db res = 0;
	rep(i, 1, n) {
		db dx = x - ob[i].x;
		db dy = y - ob[i].y;
		res += sqrt(dx * dx + dy * dy) * ob[i].w;
	}
	return res;
}
const db T0 = 3000;
const db D = 0.996;
const db Tend = 1e-15; // 调参数！
void SA() { // 模拟退火
	db T = T0;
	while (T > Tend) {
		db nxx = ansx + (rand() + rand() - RAND_MAX) * T;
		db nxy = ansy + (rand() + rand() - RAND_MAX) * T;
		db delta = Energy(nxx, nxy) - Energy(ansx, ansy);
		if (delta < 0) ansx = nxx, ansy = nxy;
		else if (exp(-delta / T) * RAND_MAX > rand()) ansx = nxx, ansy = nxy;
		T *= D;
	}
}
int Main() {
	srand(time(0));
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	rep(i, 1, n) {
		cin >> ob[i].x >> ob[i].y >> ob[i].w;
		ansx += ob[i].x;
		ansy += ob[i].y;
	}
	ansx /= n, ansy /= n; // 随便选个初始位置，这里选的是平均
	answ = Energy(ansx, ansy);
	SA(), SA(), SA();
	cout << std::fixed << std::setprecision(3) << ansx << ' ' << ansy;
	return 0;
}