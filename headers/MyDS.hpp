#ifndef RICH_MYDS
#define RICH_MYDS

#include <cstddef>
#include <queue>
#include <cassert>

namespace Rich {
namespace MyDS {
template<const size_t N>
class Bitset {
	using value_type = unsigned long long;
	bool Val(size_t pos) const { return (v[pos >> 6] >> (pos & 63)) & 1; }
  public:
	static constexpr size_t len = (N + 63) >> 6;
	value_type v[len];
	Bitset() { Reset(); }
	void Reset() { memset(v, 0, sizeof v); }
	void Reset(size_t pos) { v[pos >> 6] &= ~(1ull << (pos & 63)); }
	void Set(size_t pos) { v[pos >> 6] |= 1ull << (pos & 63); }
	void Flip(size_t pos) { v[pos >> 6] ^= 1ull << (pos & 63); }
	bool operator[](size_t pos) const { return Val(pos); }

	Bitset &operator |= (const Bitset &oth) { for (size_t i = 0; i < len; ++i) v[i] |= oth.v[i]; return *this; }
	Bitset &operator &= (const Bitset &oth) { for (size_t i = 0; i < len; ++i) v[i] &= oth.v[i]; return *this; }
	Bitset &operator ^= (const Bitset &oth) { for (size_t i = 0; i < len; ++i) v[i] ^= oth.v[i]; return *this; }
	Bitset operator | (const Bitset &oth) { Bitset res = *this; res |= oth; return res; }
	Bitset operator & (const Bitset &oth) { Bitset res = *this; res &= oth; return res; }
	Bitset operator ^ (const Bitset &oth) { Bitset res = *this; res ^= oth; return res; }

	bool None() const { for (size_t i = 0; i < len; ++i) if (v[i] != 0) return false; return true; }
	bool Any() { return !None(); }
};
template<class T> class RemoveTreap {
	using value_type = T;
	using size_type = size_t;
	std::priority_queue<value_type> q1, q2;
	void Update() noexcept { while (!q1.empty() && !q2.empty() && q1.top() == q2.top()) q1.pop(), q2.pop(); }
  public:
	constexpr RemoveTreap() noexcept : q1(), q2() {}
	constexpr void Clear() noexcept { while (!q1.empty()) q1.pop(); while (!q2.empty()) q2.pop(); }
	void Push(value_type v) noexcept { q1.push(v); }
	void Remove(value_type v) noexcept { q2.push(v); }
	size_type Size() noexcept { Update(); return q1.size(); }
	bool Empty() noexcept { Update(); return q1.empty(); }
	value_type Top() noexcept { Update(); return q1.top(); }
};
template<class T, const std::size_t N>
class Queue {
	using value_type = T;
	using size_type = std::size_t;
	value_type q[N];
	size_type head, tail;
  public:
	constexpr Queue() noexcept : head(0), tail(0) {}
	constexpr void Clear() noexcept { head = tail = 0; }
	constexpr bool Empty() const noexcept { return head == tail; }
	constexpr size_type Size() const noexcept { return tail - head; }
	constexpr value_type operator[](size_type x) const noexcept { assert(x > 0); assert(head + x - 1 < tail); return q[head + x - 1]; }
	constexpr value_type Front() const noexcept { assert(!Empty()); return q[head]; }
	constexpr value_type Back() const noexcept { assert(!Empty()); return q[tail - 1]; }
	constexpr void Push(value_type x) noexcept { assert(tail < N); q[tail++] = std::move(x); }
	constexpr void PopFront() noexcept { assert(!Empty()); ++head; }
	constexpr void PopBack() noexcept { assert(!Empty()); --tail; }
};
template<class T, const std::size_t N>
class Stack {
	using value_type = T;
	using size_type = std::size_t;
	value_type s[N];
	size_type top;
  public:
	constexpr Stack() noexcept : top(0) {}
	constexpr void Clear() noexcept { top = 0; }
	constexpr bool Empty() const noexcept { return top == 0; }
	constexpr size_type Size() const noexcept { return top; }
	constexpr value_type operator[](size_type x) const noexcept { assert(x > 0); assert(x <= top); return s[x - 1]; }
	constexpr value_type Top() const noexcept { assert(!Empty()); return s[top - 1]; }
	constexpr void Push(value_type x) noexcept { assert(top < N); s[top++] = std::move(x); }
	constexpr void Pop() noexcept { assert(!Empty()); --top; }
};
} using namespace MyDS;
}
#endif // RICH_MYDS
