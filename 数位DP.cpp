#include "headers/basic.h"
const int base = 10;
int a[30]; // 拆位数组
int dp[60][60][2][2]; // 记忆化数组, dp[pos] 定义为在没有限制没有前导零的情况, 从 pos 位开始填的答案
// 状态数随题目条件改变, 一般不止一维, 记得初始化为 -1
// pos 表示还有几位要填
// limit 表示是否有最高位限制P8766
// lead 表示是否填的数全是前导 0 , 这里 0 也会被判成前导 0 , 不过一般不影响结果
// st 是与题目相关的状态, 数量和名字都依据题目变化
int Dfs(int pos, int st, bool limit, bool lead) {
	if (pos == 0) return 1; // 递归到底层, 满足要求就返回 1
	if (dp[pos][st][limit][lead] != -1) // 所有限制条件全部加入
		return dp[pos][st][limit][lead]; // 状态搜过则直接返回
	int up = limit ? a[pos] : base - 1; // 当前位最高能填多少
	int res = 0;
	rep(i, 0, up) // 一些与题目要求去判断
	res += Dfs(pos - 1, st, limit && (i == up), lead && (i == 0));
	return dp[pos][st][limit][lead] = res; // 加入记忆化数组
}
int calc(int x) {
	Mem(dp, -1);
	if (x == 0) return 1; // 特判 0
	int len = 0;
	while (x) a[++len] = x % base, x /= base;
	return Dfs(len, 0, true, true);
}
