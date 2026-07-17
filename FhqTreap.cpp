#include "headers/basic.h"
template<typename Tp, int N>
class FhqTreap {// 范浩强无旋 treap
  private:
	int cnt;
	struct Node {
		int lson, rson; // 左右儿子
		Tp val; // 值
		int key, size; // 随机优先级, 子树大小
		Node(): lson(0), rson(0), val(0), key(0), size(0) {}
	} t[N];
#define ls(p) (t[p].lson)
#define rs(p) (t[p].rson)
#define val(p) (t[p].val)
#define key(p) (t[p].key)
#define size(p) (t[p].size)
	int root;
  public:
	FhqTreap() { BuildTreap(); }
	void Insert(Tp val) { // 插入值为 val 的节点
		int x, y;
		Split(root, val, x, y);
		root = Merge(Merge(x, NewNode(val)), y);
	}
	void Delete(Tp val) { // 删除值为 val 的节点
		int x, y, z;
		Split(root, val, x, z); // 把 root 树分为 x, z 两棵树, <= val 的为 x 树, > val 的为 z 树
		Split(x, val - 1, x, y); // 把 x 树分为 x, y 两棵树, <= val - 1 的为 x 树, == val 的为 y 树
		y = Merge(ls(y), rs(y)); // 直接让 y 树的左右儿子进行合并, 忽略 y 节点(删除 y 点)
		root = Merge(Merge(x, y), z); // 把 x, y 合并, 再与原来的 z 树合并
	}
	int Rank(Tp val) {//查排名
		int x, y;
		Split(root, val - 1, x, y); // 按 val - 1 分裂
		int res = size(x) + 1; // x 树大小 + 1 就是排名
		root = Merge(x, y); // 把 x, y 树合并, 还原 root
		return res;
	}
	Tp Kth(int k) { return Kth(root, k); }
	Tp Kth(int p, int k) { // 查排名第 k
		int tmp = size(ls(p)) + 1; // 当前节点排名 = 左子树节点个数 + 1
		if (tmp == k) return val(p);
		if (tmp > k) return Kth(ls(p), k); // 在左子树里寻找
		if (tmp < k) return Kth(rs(p), k - tmp); // 已经找到 tmp 个比他小的, 再找 k - tmp
	}
	Tp Prev(Tp val) { // 查前驱
		int x, y;
		Split(root, val - 1, x, y);
		Tp res = Kth(x, size(x)); // 前驱即在x树内排名为 size 的数值
		root = Merge(x, y);
		return res;
	}
	Tp Next(Tp val) { // 查后继
		int x, y;
		Split(root, val, x, y);
		Tp res = Kth(y, 1); // 后继即在 y 树内排名为 1 的数值
		root = Merge(x, y);
		return res;
	}
  private:
	int NewNode(Tp val) { // 创建值为 val 的新节点
		int x = ++cnt;
		ls(x) = rs(x) = 0;
		size(x) = 1;
		val(x) = val;
		key(x) = Random::Rand(); // 随机优先级
		return x; // 返回节点编号
	}
	void BuildTreap() {
		NewNode(INF);
		NewNode(-INF);
		root = 1, rs(root) = 2;
		PushUp(root);
	}
	void PushUp(int p) { // 更新节点子树大小
		if (p == 0) return;
		size(p) = size(ls(p)) + size(rs(p)) + 1;
	}
	void Split(int p, Tp val, int &x, int &y) { // 将 p 子树以按 val 拆成 x 和 y 子树, 其中 x 中的点 <= val, y 中的点 > val
		if (p == 0) {
			x = y = 0; // 分裂到头了
			return;
		}
		if (val(p) <= val) { // 当前节点小, 放 x 上
			x = p; // x 上暂放 p 子树, 去看 p 的右子树
			Split(rs(p), val, rs(p), y); // 去看 p 右子树, 如果有 <= key 的应保留在 p 右子树上(最后给 x), 否则放在 y 上
		}
		else {
			y = p;
			Split(ls(p), val, x, ls(p)); // 去看 p 左子树, 如果有 > key 的应放在 p 左子树上(最后给 y), 否则放在 x 上
		}
		PushUp(p); // 防止更新 0 点
	}
	void SplitByRank(int p, int k, int &x, int &y) {
		if (p == 0) { x = y = 0; return; }
		if (size(ls(p)) + 1 <= k) {
			x = p;
			SplitByRank(rs(p), k - size(ls(p)) - 1, rs(p), y);
		}
		else {
			y = p;
			SplitByRank(ls(p), k, x, ls(p));
		}
		PushUp(p);
	}
	int Merge(int x, int y) { // 合并 x, y 为根的树, x 子树的值 <= y 子树的值, 返回根节点
		if (x == 0 || y == 0) return x | y; // 有 1 个子树为空返回另一个子树
		if (key(x) > key(y)) { // x 在堆中是在 y 的上方,而值小于 y , 故在 y 的左上方
			rs(x) = Merge(rs(x), y); // x 的右子树和 y 合并
			PushUp(x);
			return x;
		}
		else { // x 在 y 的左下方
			ls(y) = Merge(x, ls(y)); // x 和 y 的左子树合并
			PushUp(y);
			return y;
		}
	}
#undef ls
#undef rs
#undef val
#undef key
#undef size
};
