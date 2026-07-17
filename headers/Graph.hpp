#ifndef RICH_GRAPH
#define RICH_GRAPH

#include <vector>

namespace Rich {
namespace Graph {
template<class T = int>
class ChainForwardStar {
	using weight_type = T;
	using size_type = std::size_t;
	using point_type = unsigned int;
	using edge_type = int;
  public:
	struct Edge { edge_type nx; point_type v; weight_type w; };
	std::vector<edge_type> h;
	std::vector<Edge> e;
	constexpr ChainForwardStar(size_type pt = 0, size_type ed = 0) noexcept : h(pt, -1) { if (ed > 0) e.reserve(ed); }
	void ResizePoint(size_type pt) noexcept { if (pt >= h.size()) h.resize(std::max(pt + 1, h.size() + h.size() / 2), -1); }
	void ResizeEdge(size_type ed) noexcept { if (ed > e.capacity()) e.reserve(ed); }
	void Resize(size_type pt, size_type ed) noexcept { ResizePoint(pt); ResizeEdge(ed); }
	void Clear() noexcept { e.clear(); std::fill(h.begin(), h.end(), -1); }
	void AddEdge(point_type u, point_type v, weight_type w = 1) noexcept { ResizePoint(static_cast<size_type>(std::max(u, v))); e.push_back({h[u], v, w}); h[u] = e.size() - 1; }
	void AddEdgeUndir(point_type u, point_type v, weight_type w = 1) noexcept { AddEdge(u, v, w); AddEdge(v, u, w); }
	template<class Func>
	void ForEach(point_type u, Func func) const noexcept { if (static_cast<size_type>(u) >= h.size()) return; for (edge_type i = h[u]; i != -1; i = e[i].nx) func(e[i].v, e[i].w); }
};
template<class T = int>
class AdjacencyList {
	using weight_type = T;
	using size_type = std::size_t;
	using point_type = unsigned int;
  public:
	struct Edge {
		point_type v; weight_type w;
		Edge(point_type v_, weight_type w_) : v(v_), w(w_) {}
	};
	std::vector<std::vector<Edge> > e;
	constexpr AdjacencyList(size_type pt = 0) noexcept : e(pt) {}
	constexpr void ResizePoint(size_type pt) noexcept { if (pt >= e.size()) e.resize(std::max(pt + 1, e.size() + e.size() / 2)); }
	constexpr void Clear() noexcept { e.clear(); }
	constexpr void ClearRemain() noexcept { for (auto &edge : e) edge.clear(); }
	void AddEdge(point_type u, point_type v, weight_type w = 1) noexcept { ResizePoint(static_cast<size_type>(u)); e[u].emplace_back(v, w); }
	void AddEdgeUndir(point_type u, point_type v, weight_type w = 1) noexcept { AddEdge(u, v, w); AddEdge(v, u, w); }
	template<class Func>
	constexpr void ForEach(point_type u, Func func) const noexcept { if (static_cast<size_type>(u) >= e.size()) return; for (const auto &edge : e[u]) func(edge.v, edge.w); }
};
} using namespace Graph;
}

#endif // #endif RICH_GRAPH
