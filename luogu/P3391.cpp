//【模板】文艺平衡树
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef string str;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
const int N = 100010;
int n, m;
struct Treap_without_rotate {
	struct node {
		int lson, rson;//左右儿子
		int val, key;//值,优先级(随机)
		int size;//子树大小
		int rev_tag;//翻转标记
		node(): lson(0), rson(0), val(0), key(0), size(0) {}
	} t[N];
	int root, cnt;
	int newnode(int val)
	//创建值为val的新节点
	{
		t[++cnt].val = val;
		t[cnt].key = rand();//优先级随机
		t[cnt].size = 1;
		return cnt;//返回节点编号
	}
	void push_up(int p)
	//更新节点子树大小
	{
		t[p].size = t[t[p].lson].size + t[t[p].rson].size + 1;
		//节点子树的大小=左子树+右子树+当前节点值的个数
		return;
	}
	void push_down(int p) {
		swap(t[p].lson, t[p].rson);
		t[t[p].lson].rev_tag ^= 1;
		t[t[p].rson].rev_tag ^= 1;
		t[p].rev_tag = 0;
	}
	void split(int p, int k, int &x, int &y)
	//将p子树以按k拆成x和y子树,其中x中的点<=k,y中全部大于k
	{
		if (!p) { //分裂到头了
			x = y = 0;
			return;
		}
		if (t[p].rev_tag)
			push_down(p);
		if (t[t[p].lson].size + 1 <= k) { //当前节点小,放x上
			x = p;//x上暂时放的p子树,还要去看p的右子树
			split(t[p].rson, k - t[t[p].lson].size - 1, t[p].rson, y);
			//去看p右子树,如果有<key的则应该保留在p右子树上(最后给x),否则放在y上
		}
		else {
			y = p;
			split(t[p].lson, k, x, t[p].lson);
			//去看p左子树,如果有>=key的则应该放在p左子树上(最后给y), 否则放在x上
		}
		push_up(p);
	}
	int merge(int x, int y)
	//合并x,y子树,其中x子树的值<=y子树的值,返回根节点
	{
		if (!x || !y) return x + y; //x如果有一个子树为空则返回另一个子树
		if (t[x].key > t[y].key) { //x在堆中是在y的上方,而值小于y,故在y的左上方
			if (t[x].rev_tag)
				push_down(x);
			if (t[y].rev_tag)
				push_down(y);
			t[x].rson = merge(t[x].rson, y); //让x的右子树和y合并
			push_up(x);
			return x;
		}
		else { //x在y的左下方
			if (t[x].rev_tag)
				push_down(x);
			if (t[y].rev_tag)
				push_down(y);
			t[y].lson = merge(x, t[y].lson); //x和y的左子树合并
			push_up(y);
			return y;
		}
	}
	void insert(int val)
	//插入值为val的节点
	{
		int x, y;
		split(root, val, x, y);
		root = merge(merge(x, newnode(val)), y);
		return;
	}
	void delet(int val)
	//删除值为val的节点
	{
		int x, y, z;
		split(root, val, x, z);//把root为根节点的树分为AB两棵树,<=val的A树树根为x,B树树根z
		split(x, val - 1, x, y);;//把x为根节点的树分为CD两棵树,<=val-1的C树树根为x,D树树根y
		//x<=val ,再分x <= val- 1,y就是=val的树
		y = merge(t[y].lson, t[y].rson);//直接让y树的左右儿子进行合并,忽略y节点,删除y点
		root = merge(merge(x, y), z);//先把CD合并，再与原来的B树进行合并
		return;
	}
	int get_rank(int val)
	//按值查排名
	{
		int x, y;
		split(root, val - 1, x, y);//按val-1分割,x子树大小+1就是排名
		val = t[x].size + 1;//储存x的大小+1
		root = merge(x, y);//重新把x,y子树合并，还原root
		return val;
	}
	int get_val(int p, int k)
	//按排名查值
	{
		int tmp = t[t[p].lson].size + 1;//当前节点排名tmp=他的左子树节点个数+1
		if (tmp == k) return t[p].val;//刚好等于k,即为找到了
		if (tmp > k) return get_val(t[p].lson, k);//说明应该在左子树里继续寻找
		else return get_val(t[p].rson, k - tmp);//说明已经找到tmp个比他小的,再继续找k-tmp
	}
	int get_pre(int val)
	//查询前驱
	{
		int x, y, res;
		split(root, val - 1, x, y);
		res = get_val(x, t[x].size);//然后找A树内的最大值（即在A树内查询排名为 size 的数值）
		root = merge(x, y);
		return res;
	}
	int get_next(int val)
	//查询后继
	{
		int x, y, res;
		split(root, val, x, y);
		res = get_val(y, 1);//然后找B树内的最小值即在B树内查询排名为 1 的数值
		root = merge(x, y);
		return res;
	}
	void dfs(int p) {
		if (t[p].rev_tag)
			push_down(p);
		if (t[p].lson)
			dfs(t[p].lson);
		cout << t[p].val << ' ';
		if (t[p].rson)
			dfs(t[p].rson);
		return;
	}
} T;
int x, y, z;
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		T.newnode(i);
		T.root = T.merge(T.root, i);
	}
	while (m--) {
		int a, b;
		cin >> a >> b;
		T.split(T.root, b, x, y);
		T.split(x, a - 1, x, z);
		T.t[z].rev_tag ^= 1;
		T.root = T.merge(T.merge(x, z), y);
	}
	T.dfs(T.root);
	return 0;
}
