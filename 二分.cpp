#include "headers/basic.h"
bool check(int x) {
	return x;
}
int Erfen() {
	int l = 0, r = 100;
	// 寻找「满足条件的最小值」（下界）
	while (l < r) {
		int mid = (l + r) >> 1; // 向下取整（不+1）
		if (check(mid))			// 若mid满足条件，说明答案可能在左边（包括mid）
			r = mid;			// 收缩右边界
		else					// 若mid不满足，答案一定在右边
			l = mid + 1;   		 // 收缩左边界
	}
	// 结束时 l == r，即为最小有效解
	// 寻找「满足条件的最大值」（上界）
	while (l < r) {
		int mid = (l + r + 1) >> 1;  // 向上取整（+1）
		if (check(mid))            // 若mid满足条件，说明答案可能在右边（包括mid）
			l = mid;                 // 收缩左边界
		else                    // 若mid不满足，答案一定在左边
			r = mid - 1;             // 收缩右边界
	}
	// 结束时 l == r，即为最大有效解
	// l <= r 通常用于「查找具体目标值」的场景（找到则返回，找不到返回 -1），
	int nums[10], target;
	while (l <= r) {
		int mid = (l + r) >> 1;
		if (nums[mid] == target) return mid;  // 找到目标
		else if (nums[mid] < target) l = mid + 1;
		else r = mid - 1;
	}
	return -1;  // 未找到
}
//总结：选择依据
//循环条件 l < r：用于寻找「最小 / 最大有效解」，最终 l == r 即为答案。
//循环条件 l <= r：用于寻找「具体目标值」，可能找不到（结束时 l > r）。
//mid 是否 +1：
//找「最小值」：mid = (l + r) >> 1（向下取整），避免跳过可能的解。
//找「最大值」：mid = (l + r + 1) >> 1（向上取整），避免死循环。



void Bound() {
	std::vector<int> v; int x;
	using std::lower_bound; using std::upper_bound;
	lower_bound(v.begin(), v.end(), x); // 返回 第一个 ≥ x 的元素迭代器
	upper_bound(v.begin(), v.end(), x); // 返回 第一个 > x 的元素迭代器
	// 等于 x 的元素区间：[lower_bound(x), upper_bound(x) - 1]
	// 存在 x：lower_bound(x) != upper_bound(x)
	// 不存在 x：lower_bound(x) == upper_bound(x)
	
	int idx;
	// 第一个 >= x
	idx = lower_bound(v.begin(), v.end(), x) - v.begin();
	// 第一个 > x
	idx = upper_bound(v.begin(), v.end(), x) - v.begin();
	// 第一个 == x	同>=x，需验证元素是否等于 x
	// 最后一个 == x
	idx = upper_bound(v.begin(), v.end(), x) - v.begin() - 1;
	// 最后一个 <= x
	idx = upper_bound(v.begin(), v.end(), x) - v.begin() - 1;
	// 最后一个 < x
	idx = lower_bound(v.begin(), v.end(), x) - v.begin() - 1;
	
}
