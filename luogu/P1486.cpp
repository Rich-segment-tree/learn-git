//���Ƶĳ���Ա
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef string str;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
//ifstream is("fen.in", ios::in);
//ofstream os("fen.out", ios::out);
//#define cin is
//#define cout os
#define int long long
const int N = 300010, INF = INT_MAX;
int n, minn, increase, ans;
int tmp;
struct Treap {
	int root, cnt;
	struct node {
		int lson, rson;//���Ҷ���
		int val, key;//ֵ,���ȼ�(���)
		int tot, size;//ֵ�ĸ���,������С
	} t[N];
#define ls t[p].lson
#define rs t[p].rson
	int newnode(int val) { //����ֵΪval���½ڵ�
		t[++cnt].val = val;
		t[cnt].key = rand();//���ȼ����
		t[cnt].tot = t[cnt].size = 1;
		return cnt;//���ؽڵ���
	}
	void pushup(int p) { //���½ڵ�������С
		t[p].size = t[ls].size + t[rs].size + t[p].tot;
		//�ڵ������Ĵ�С=������+������+��ǰ�ڵ�ֵ�ĸ���
		return;
	}
	void build_treap() { //������
		newnode(INF);
		root = 1;
		pushup(root);
		return;
	}
	int getval(int p, int k) { //ѯ�ʵ�k��
		if (!p) return INF;//����ڵ�Ϊ�շ���INF
		if (t[ls].size >= k) return getval(ls, k);
		if (t[ls].size + t[p].tot >= k) return t[p].val;
		return getval(rs, k - t[ls].size - t[p].tot);
	}
	void zig(int &p) { //����
		int q = ls;
		ls = t[q].rson;
		t[q].rson = p;
		p = q;
		pushup(rs);
		pushup(p);
		return;
	}
	void zag(int &p) { //����
		int q = rs;
		rs = t[q].lson;
		t[q].lson = p;
		p = q;
		pushup(ls);
		pushup(p);
		return;
	}
	void insert(int &p, int val) { //����ֵΪval���½ڵ�
		if (!p) { //����Ϊ��,�½�
			p = newnode(val);
			return;
		}
		if (val == t[p].val) { //���ֵ�͵�ǰ�ڵ���ͬ
			t[p].tot++;//������1�ͺ�
			pushup(p);//���µ�ǰ������С
			return;
		}
		if (val < t[p].val) {
			insert(ls, val);//Ҫ�嵽���
			if (t[p].key < t[ls].key)//������ȼ�������
				zig(p);//����
		}
		else {
			insert(rs, val);//Ҫ�嵽�ұ�
			if (t[p].key < t[rs].key)//������ȼ�������
				zag(p);//����
		}
		pushup(p);//���½ڵ�������С
		return;
	}
	void decrease(int &p, int k) {
		if (!p) return;
		if (t[p].val + increase - k < minn) {
			ans += t[ls].size + t[p].tot;
			p = rs;
			decrease(p, k);
		}
		else {
			decrease(ls, k);
			if (t[p].key < t[ls].key)
				zig(p);
			else if (t[p].key < t[rs].key)
				zag(p);
		}
		pushup(p);
	}
	void de() {
		for (int i = 1; i <= cnt; i++)
			cout << "t[" + to_string(i) + "].lson=" << t[i].lson << " rson=" << t[i].rson << " val=" << t[i].val
			     << " key=" << t[i].key << " tot=" << t[i].tot << " size=" << t[i].size << '\n';
	}
} T;
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	T.build_treap();
	cin >> n >> minn;
	while (n--) {
		char x;
		int k;
		cin >> x >> k;
		if (x == 'I') {
			if (k < minn)
				continue;
			T.insert(T.root, k - increase);
		}
		if (x == 'A')
			increase += k;
		if (x == 'S') {
			T.decrease(T.root, k);
			increase -= k;
		}
		if (x == 'F') {
			if (T.t[T.root].size - 1 < k)
				cout << "-1\n";
			else {
				int tmp = T.getval(T.root, T.t[T.root].size - k);
				if (tmp < INF && tmp > -INF)
					cout << tmp + increase << '\n';
				else
					cout << "-1\n";
			}
		}
	}
	cout << ans;
	//	cout << ' ' << sum;
	return 0;
}
/*
9 10
I 60
I 70
S 50
F 2
I 30
S 15
A 5
F 1
F 2

*/
