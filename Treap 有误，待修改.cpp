#include "headers/basic.h"
template<typename Tp, const int N>
class Treap { // 旋转 treap
  private:
	int cnt;
	struct Node {
		int lson, rson; // 左右儿子
		Tp val; // 值
		int key, tot, size; // 随机优先级, 值的个数, 子树大小
		Node(): lson(0), rson(0), val(0), key(0), tot(0), size(0) {}
	} t[N];
#define ls(p) (t[p].lson)
#define rs(p) (t[p].rson)
#define val(p) (t[p].val)
#define key(p) (t[p].key)
#define tot(p) (t[p].tot)
#define size(p) (t[p].size)
  public:
	int root;
	Treap() { BuildTreap(); }
	void Insert(int &p, Tp val) { // 插入值为 val 的新节点
		if (p == 0) { // 子树为空, 新建
			p = NewNode(val);
			return;
		}
		if (val == val(p)) { // 如果值和当前节点相同
			++tot(p); // 个数加 1
			Update(p); // 更新子树大小
			return;
		}
		if (val < val(p)) {
			Insert(ls(p), val); // 要插到左边
			if (key(p) < key(ls(p))) // 不满足优先级
				RRotate(p); // 右旋
		}
		else {
			Insert(rs(p), val); // 要插到右边
			if (key(p) < key(rs(p))) // 不满足优先级
				LRotate(p); // 左旋
		}
		Update(p); // 更新节点子树大小
	}
	void Delete(int &p, Tp val) { // 删除 1 个值为 val 的节点
		if (p == 0) return; // 为空直接返回
		if (val == val(p)) { // 找到值为 val 的节点
			if (tot(p) > 1) { // 个数超过一个
				--tot(p); // 个数减 1
				Update(p); // 更新子树大小
				return;
			}
			if (ls(p) || rs(p)) { // 存在子树
				if (rs(p) == 0 || key(ls(p)) > key(rs(p))) {
					RRotate(p);
					Delete(rs(p), val);
				} // 右旋
				else {
					LRotate(p);
					Delete(ls(p), val);
				} // 左旋
				Update(p); // 更新子树大小
			}
			else p = 0; // 到叶子节点
			return;
		}
		val <= val(p) ? Delete(ls(p), val) : Delete(rs(p), val); // 递归查找要删除的数的位置
		Update(p); // 更新节点子树大小
	}
	int Rank(int p, Tp val) { // 查排名
		if (p == 0) return 0; // 节点为空返回 0
		if (val == val(p)) return size(ls(p)) + 1; // 左子树个数 + 1 就是排名
		if (val < val(p)) return Rank(ls(p), val); // 去左子树里面查找
		return Rank(rs(p), val) + size(ls(p)) + tot(p); // 同时左子树个数 + 当前节点个数 <= 他
	}
	Tp Kth(int p, int k) { // 查排名第 k 的值
		if (p == 0) return INF; // 节点为空返回 INF
		if (size(ls(p)) >= k) return Kth(ls(p), k); // 向左查找
		if (size(ls(p)) + tot(p) >= k) return val(p); // 当前就是第 k 大的数
		return Kth(rs(p), k - size(ls(p)) - tot(p)); // 在右子树里找剩下的
	}
	Tp Prev(Tp val) { // 查前驱
		Tp res = -INF;
		int p = root;
		while (p) {
			if (val >= val(p)) {
				res = val(p);
				p = rs(p);
			}
			else p = ls(p);
		}
		return res;
	}
	Tp Next(Tp val) { // 查后继
		Tp res = INF;
		int p = root;
		while (p) {
			if (val <= val(p)) {
				res = val(p);
				p = ls(p);
			}
			else p = rs(p);
		}
		return res;
	}
  private:
	int NewNode(Tp val) { // 创建值为 val 的新节点
		++cnt;
		val(cnt) = val;
		key(cnt) = rand();//随机优先级
		tot(cnt) = size(cnt) = 1;
		return cnt; // 返回节点编号
	}
	void Update(int p) { //更新节点子树大小
		size(p) = size(ls(p)) + size(rs(p)) + tot(p);
		// 节点子树的大小 = 左子树 + 右子树 + 当前节点值的个数
	}
	void BuildTreap() {
		NewNode(-INF);
		NewNode(INF);
		root = 1, rs(root) = 2;
		Update(root);
	}
	void RRotate(int &p) { // 右旋
		int q = ls(p);
		ls(p) = rs(q);
		rs(q) = p;
		p = q;
		Update(rs(q));
		Update(p);
	}
	void LRotate(int &p) { // 左旋
		int q = rs(p);
		rs(p) = ls(q);
		ls(q) = p;
		p = q;
		Update(ls(p));
		Update(p);
	}
#undef ls
#undef rs
#undef val
#undef key
#undef tot
#undef size
};
