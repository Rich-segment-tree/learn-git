//【模板】字典树
#include <bits/stdc++.h>
using namespace std;
using str = std::string;
#define Mem(a, b) memset(a, b, sizeof a)
const int N = 3e6 + 10;
int t, n, q;
int GetNum(char ch) {//char->int
	if ('A' <= ch && ch <= 'Z') //大写
		return ch - 'A';
	else if ('a' <= ch && ch <= 'z') //小写
		return ch - 'a' + 26;
	else  //数字
		return ch - '0' + 52;
}
class Trie {//还是有点动态开点的字典树
  private:
	struct Node {
		int son[65];
		int pass;//有多少个单词经过这个节点，实际上就是有多少个前缀
		Node() {
			Clear();
		}
		void Clear() {//单点清空
			Mem(son, -1);
			pass = 0;
		}
	} t_[N];
	int cnt_;//节点数
	int NewNode() { return ++cnt_; }

  public:
	void Clear() {
		for (int i = 0; i <= cnt_; ++i)
			t_[i].Clear();
		cnt_ = 0;
	}
	void Insert(str s) {
		int p = 0;
		for (char ch : s) { //遍历
			int c = GetNum(ch);//将字符转化为下标
			if (t_[p].son[c] == -1) //如果以前没有这个节点，就创建一个
				t_[p].son[c] = NewNode();
			p = t_[p].son[c];//移动到儿子上
			++t_[p].pass;
		}
	}
	int Find(str s) {
		int p = 0;
		for (char ch : s) {
			int c = GetNum(ch);
			if (t_[p].son[c] == -1) { //发现这个地方没出现过这个字母
				return 0;//肯定不是任何一个字符串的前缀
			}
			p = t_[p].son[c];
		}
		return t_[p].pass;
	}
} T;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin >> t;
	while (t--) {
		T.Clear();//多测不清空，半天滴不出
		cin >> n >> q;
		while (n--) {
			str s;
			cin >> s;
			T.Insert(s);
		}
		while (q--) {
			str s;
			cin >> s;
			cout << T.Find(s) << '\n';
		}
	}
	return 0;//好习惯
}
