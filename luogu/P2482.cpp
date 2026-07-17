//[SDOI2010] 猪国杀
#include <bits/stdc++.h>
using namespace std;
struct pig {
	int cardsize, blood, next, last;
	char id, card[2010];
	bool zgln;
} p[20];
char id_in_zhu[11], card_dui[2010], tmp[10];
//在主公眼里这只猪的身份
int n, m, fz_sum;
bool end_;
void get_pai(int x) { //摸牌
	if (!m) m++;
	p[x].card[++p[x].cardsize] = card_dui[m];
	m--;
}
void jisha(int x1, int x2) { //击杀
	for (int i = 1; i <= p[x2].cardsize; i++)
		if (p[x2].card[i] == 'P') { //判断是否有【桃】
			p[x2].card[i] = 'U';
			p[x2].blood++;
			return ;
		}
	p[p[x2].next].last = p[x2].last;//死亡后改变攻击距离
	p[p[x2].last].next = p[x2].next;
	if (x2 == 1) {
		end_ = true;
		return ;
	}
	if (p[x2].id == 'F')
		fz_sum--;
	if (!fz_sum) { //没有反贼游戏结束
		end_ = true;
		return ;
	}
	if (p[x2].id == 'F') //击杀反贼摸三张牌
		get_pai(x1), get_pai(x1), get_pai(x1);
	if (p[x2].id == 'Z' && p[x1].id == 'M') //如果主公把忠臣杀了那就要弃牌
		p[x1].cardsize = 0, p[x1].zgln = 0;
}
void Kill(int x1, int x2) { //杀
	for (int i = 1; i <= p[x2].cardsize; i++)
		if (p[x2].card[i] == 'D') {
			p[x2].card[i] = 'U';
			return ;
		}
	p[x2].blood--;
	if (!p[x2].blood) jisha(x1, x2);
	//每次造成伤害都要判断被攻击者是否空血
}
bool wu_xie_ke_ji(int x1, int x2, int x3) { //无懈可击
	int i = x1;
	while (1) {
		if (x3 == 1) {
			if (id_in_zhu[x2] == p[i].id || (id_in_zhu[x2] == 'M' && p[i].id == 'Z') || (id_in_zhu[x2] == 'Z' && p[i].id == 'M'))
				//假如是敌对的那就【无懈可击】掉
				for (int j = 1; j <= p[i].cardsize; ++j)
					if (p[i].card[j] == 'J') {
						p[i].card[j] = 'U';
						id_in_zhu[i] = p[i].id;
						return !wu_xie_ke_ji(i, x1, 0);
					}
		}
		else {
			if (((p[i].id == 'M' || p[i].id == 'Z') && id_in_zhu[x1] == 'F') || (p[i].id == 'F' && (id_in_zhu[x1] == 'M' || id_in_zhu[x1] == 'Z')))
				for (int j = 1; j <= p[i].cardsize; ++j)
					if (p[i].card[j] == 'J') {
						p[i].card[j] = 'U';
						id_in_zhu[i] = p[i].id;
						return !wu_xie_ke_ji(i, x1, 0);
					}
		}
		i = p[i].next;
		if (i == x1) break; //没有人用无懈可击
	}
	return 0;
}
void nan_man_ru_qin(int x1) { //南蛮入侵
	for (int x2 = p[x1].next; x2 != x1; x2 = p[x2].next)
		if (!wu_xie_ke_ji(x1, x2, 1)) {
			int i;
			for (i = 1; i <= p[x2].cardsize; i++)
				if (p[x2].card[i] == 'K') {
					p[x2].card[i] = 'U';
					break;
				}
			if (i > p[x2].cardsize) {
				p[x2].blood--;
				if (x2 == 1 && id_in_zhu[x1] == 'U') id_in_zhu[x1] = 'L';
				if (!p[x2].blood) jisha(x1, x2);
				if (end_) return ;
			}
		}
}
void wan_jian_qi_fa(int x1) { //万箭齐发
	for (int x2 = p[x1].next; x2 != x1; x2 = p[x2].next)
		if (!wu_xie_ke_ji(x1, x2, 1)) {
			int i;
			for (i = 1; i <= p[x2].cardsize; i++)
				if (p[x2].card[i] == 'D') {
					p[x2].card[i] = 'U';
					break;
				}
			if (i > p[x2].cardsize) {
				p[x2].blood--;
				if (x2 == 1 && id_in_zhu[x1] == 'U') id_in_zhu[x1] = 'L';
				if (!p[x2].blood) jisha(x1, x2);
				if (end_) return ;
			}
		}
}
void jue_dou(int x1, int x2) { //决斗
	int j, k;
	if (wu_xie_ke_ji(x1, x2, 1)) return ;
	if (x1 == 1 && p[x2].id == 'Z') {
		p[x2].blood--;
		if (!p[x2].blood) jisha(x1, x2);
		return ;
	}
	j = k = 1;
	while (1) {
		while (p[x2].card[j] != 'K' && j <= p[x2].cardsize)
			++j;
		if (j > p[x2].cardsize) {
			p[x2].blood--;
			if (!p[x2].blood)
				jisha(x1, x2);
			return ;
		}
		else p[x2].card[j] = 'U';
		while (p[x1].card[k] != 'K' && k <= p[x1].cardsize)
			k++;
		if (k > p[x1].cardsize) {
			p[x1].blood--;
			if (!p[x1].blood)
				jisha(x2, x1);
			return ;
		}
		else p[x1].card[k] = 'U';
	}
}
void enter()
//进入回合
{
	char nc;//现在的手牌
	end_ = true;
	if (fz_sum) end_ = 0;
	if (end_) return ;
	for (int i = 1; i; i = p[i].next) {
		get_pai(i), get_pai(i);
		bool kill = true;
		for (int j = 1; j <= p[i].cardsize; ++j)
			if (p[i].card[j] != 'U') { //弃置了
				if (!p[i].blood) break;
				nc = p[i].card[j];
				if (nc == 'P') { //桃
					if (p[i].blood != 4) p[i].blood++, p[i].card[j] = 'U';
					continue;
				}
				if (nc == 'K') { //杀
					if (!kill && !p[i].zgln) continue;
					if (p[i].id == 'M' && id_in_zhu[p[i].next] != 'L' && id_in_zhu[p[i].next] != 'F') continue;
					if (p[i].id == 'Z' && id_in_zhu[p[i].next] != 'F') continue;
					if (p[i].id == 'F' && id_in_zhu[p[i].next] != 'Z' && id_in_zhu[p[i].next] != 'M') continue;
					p[i].card[j] = 'U';
					Kill(i, p[i].next);
					id_in_zhu[i] = p[i].id, kill = 0;
					if (end_) return ;
					continue;
				}
				if (nc == 'F') { //决斗
					if (p[i].id == 'F') {
						p[i].card[j] = 'U', jue_dou(i, 1);
						id_in_zhu[i] = p[i].id;
						if (end_) return ;
						j = 0;
						continue;
					}
					for (int k = p[i].next; k != i; k = p[k].next)
						if ((p[i].id == 'M' && (id_in_zhu[k] == 'L' || id_in_zhu[k] == 'F')) || (p[i].id == 'Z' && id_in_zhu[k] == 'F')) {
							p[i].card[j] = 'U', jue_dou(i, k);
							id_in_zhu[i] = p[i].id;
							if (end_) return ;
							j = 0;
							break;
						}
					continue;
				}
				if (nc == 'N') { //南蛮入侵
					p[i].card[j] = 'U';
					nan_man_ru_qin(i);
					if (end_) return ;
					j = 0;
					continue;
				}
				if (nc == 'W') { //万箭齐发
					p[i].card[j] = 'U';
					wan_jian_qi_fa(i);
					if (end_) return ;
					j = 0;
					continue;
				}
				if (nc == 'Z') { //诸葛连弩
					p[i].zgln = true;
					p[i].card[j] = 'U';
					j = 0;
					continue;
				}
			}
	}
}
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n >> m;
	for (int i = 1; i <= n; i++)
		p[i].next = i + 1, p[i].last = i - 1;
	//攻击距离
	p[n].next = 1, p[1].last = n;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j < 2010; ++j)
			p[i].card[j] = 'U';
		cin >> tmp; p[i].id = tmp[0];
		for (int j = 1; j <= 4; ++j)
			cin >> tmp, p[i].card[j] = tmp[0];
		p[i].cardsize = p[i].blood = 4;
		//手牌上限和血量上限都是4
		if (p[i].id == 'F') fz_sum++;
		//统计反贼的数量
		p[i].zgln = 0;
	}
	for (int i = 2; i <= n; i++)
		id_in_zhu[i] = 'U';
	id_in_zhu[1] = 'M';
	for (int i = 1; i <= m; i++)
		cin >> tmp, card_dui[m - i + 1] = tmp[0];
	enter();//进入回合
	if (p[1].blood <= 0) //看看主公有没有挂
		cout << "FP\n";
	else cout << "MP\n";
	for (int i = 1; i <= n; i++) {
		if (p[i].blood <= 0) //空血凉凉
			cout << "DEAD\n";
		else {
			for (int j = 1; j <= p[i].cardsize; ++j)
				if (p[i].card[j] != 'U')
					cout << p[i].card[j] << ' ';
			cout << '\n';
		}
	}
	return 0;
}
