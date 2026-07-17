#include "headers/basic.h"
const int N = 10;
class MonotonicQueue { // 区间最小值单调队列
  public:
	int k;
	struct Node {
		int id, val;
	};
  private:
	Node q[N];
	int head, tail;
  public:
	MonotonicQueue(int k_): k(k_), head(1), tail(0) {}
	Node Front() {
		return q[head];
	}
	Node Back() {
		return q[tail];
	}
	void PushBack(int id, int x) {
		while (head < tail && id - k > q[head].id)
			++head;
		while (head < tail && x <= q[tail].val)
			--tail;
		q[++tail] = {id, x};
	}
};
void MonotonicStack() {
	stack<int> stk;
	int a[10];
	rep(i, 1, 10) {
		while (!stk.empty() && a[stk.top()] < a[i])
			stk.pop();
		stk.push(i);
	}
}

