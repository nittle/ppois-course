#pragma once

#include <algorithm>
#include <functional>
#include <iostream>
#include <iterator>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

// Sorting (selection sort, bucket sort)

template <class Iterator, class Comp>
void selectionSort(Iterator first, Iterator last, Comp comp) {
    for (auto it = first; it != last; ++it) {
        auto minIt = it;
        for (auto jt = std::next(it); jt != last; ++jt) {
            if (comp(*jt, *minIt)) minIt = jt;
        }
        if (minIt != it) std::iter_swap(it, minIt);
    }
}

template <class Iterator>
void selectionSort(Iterator first, Iterator last) {
    selectionSort(first, last, std::less<typename std::iterator_traits<Iterator>::value_type>());
}

// Bucket sort for numeric-like types. Works with random-access ranges/containers via iterators.
template <class Iterator, class Comp = std::less<typename std::iterator_traits<Iterator>::value_type>>
void bucketSort(Iterator first, Iterator last, Comp comp = Comp()) {
    using T = typename std::iterator_traits<Iterator>::value_type;
    auto n = std::distance(first, last);
    if (n <= 1) return;

    T minVal = *first;
    T maxVal = *first;
    for (auto it = first; it != last; ++it) {
        if (*it < minVal) minVal = *it;
        if (maxVal < *it) maxVal = *it;
    }
    if (!(minVal < maxVal)) return; // all equal

    std::size_t bucketCount = static_cast<std::size_t>(n);
    std::vector<std::vector<T>> buckets(bucketCount);
    for (auto it = first; it != last; ++it) {
        double ratio = static_cast<double>(*it - minVal) / static_cast<double>(maxVal - minVal);
        std::size_t idx = static_cast<std::size_t>(ratio * (bucketCount - 1));
        buckets[idx].push_back(*it);
    }

    auto out = first;
    for (auto &b : buckets) {
        selectionSort(b.begin(), b.end(), comp);
        for (auto &v : b) {
            *out++ = v;
        }
    }
    (void)comp;
}

// Graph (Undirected graph, adjacency list)

template <typename T>
class Graph {
public:
    using value_type = T;
    using vertex_id = std::size_t;
    using edge_type = std::pair<vertex_id, vertex_id>;

private:
    std::vector<T> vertices_;
    std::vector<std::vector<vertex_id>> adj_; // adjacency by vertex index

    void ensureVertex(vertex_id v) const {
        if (v >= vertices_.size()) throw std::out_of_range("Vertex does not exist");
    }

    void removeEdgeInternal(vertex_id u, vertex_id v) {
        auto &au = adj_[u];
        au.erase(std::remove(au.begin(), au.end(), v), au.end());
        if (u != v) {
            auto &av = adj_[v];
            av.erase(std::remove(av.begin(), av.end(), u), av.end());
        }
    }

public:
    class VertexIterator {
        const Graph *g_;
        vertex_id idx_;
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = vertex_id;
        using difference_type = std::ptrdiff_t;
        using pointer = const vertex_id*;
        using reference = vertex_id;

        VertexIterator(const Graph *g = nullptr, vertex_id idx = 0) : g_(g), idx_(idx) {}
        vertex_id operator*() const { if (!g_ || idx_ >= g_->vertices_.size()) throw std::out_of_range("Invalid vertex iterator"); return idx_; }
        VertexIterator &operator++() { ++idx_; return *this; }
        VertexIterator operator++(int) { auto t=*this; ++(*this); return t; }
        VertexIterator &operator--() { if (idx_ == 0) throw std::out_of_range("Iterator decrement past begin"); --idx_; return *this; }
        VertexIterator operator--(int) { auto t=*this; --(*this); return t; }
        bool operator==(const VertexIterator &o) const { return g_==o.g_ && idx_==o.idx_; }
        bool operator!=(const VertexIterator &o) const { return !(*this==o); }
        vertex_id id() const { return idx_; }
        const T &value() const { if (!g_) throw std::out_of_range("Invalid iterator"); return g_->vertexValue(idx_); }
    };

    class EdgeIterator {
        const Graph *g_;
        vertex_id u_;
        std::size_t i_;
        void advanceForward() {
            while (g_ && u_ < g_->vertices_.size()) {
                while (i_ < g_->adj_[u_].size() && g_->adj_[u_][i_] < u_) ++i_; // avoid duplicates in undirected
                if (i_ < g_->adj_[u_].size()) return;
                ++u_; i_ = 0;
            }
        }
        void advanceBackward() {
            while (g_) {
                if (u_ == 0 && i_ == 0) { u_ = g_->vertices_.size(); i_ = 0; return; }
                if (i_ == 0) { if (u_ == 0) { u_ = g_->vertices_.size(); i_ = 0; return; } --u_; i_ = g_->adj_[u_].size(); continue; }
                --i_;
                if (g_->adj_[u_][i_] >= u_) return; // valid undirected edge representative
            }
        }
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = edge_type;
        using difference_type = std::ptrdiff_t;
        using pointer = void;
        using reference = edge_type;

        EdgeIterator(const Graph *g = nullptr, vertex_id u = 0, std::size_t i = 0, bool end=false)
            : g_(g), u_(u), i_(i) {
            if (!g_) return;
            if (end) { u_ = g_->vertices_.size(); i_ = 0; return; }
            advanceForward();
        }
        edge_type operator*() const {
            if (!g_ || u_ >= g_->vertices_.size() || i_ >= g_->adj_[u_].size()) throw std::out_of_range("Invalid edge iterator");
            return {u_, g_->adj_[u_][i_]};
        }
        EdgeIterator &operator++() { ++i_; advanceForward(); return *this; }
        EdgeIterator operator++(int) { auto t=*this; ++(*this); return t; }
        EdgeIterator &operator--() {
            if (!g_) return *this;
            if (u_ >= g_->vertices_.size()) {
                if (g_->vertices_.empty()) return *this;
                u_ = g_->vertices_.size() - 1;
                i_ = g_->adj_[u_].size();
            }
            advanceBackward();
            return *this;
        }
        EdgeIterator operator--(int) { auto t=*this; --(*this); return t; }
        bool operator==(const EdgeIterator &o) const { return g_==o.g_ && u_==o.u_ && i_==o.i_; }
        bool operator!=(const EdgeIterator &o) const { return !(*this==o); }
    };

    class IncidentEdgeIterator {
        const Graph *g_;
        vertex_id center_;
        std::size_t i_;
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = edge_type;
        using difference_type = std::ptrdiff_t;
        IncidentEdgeIterator(const Graph *g=nullptr, vertex_id center=0, std::size_t i=0) : g_(g), center_(center), i_(i) {}
        edge_type operator*() const {
            if (!g_ || center_ >= g_->vertices_.size() || i_ >= g_->adj_[center_].size()) throw std::out_of_range("Invalid incident iterator");
            return {center_, g_->adj_[center_][i_]};
        }
        IncidentEdgeIterator &operator++() { ++i_; return *this; }
        IncidentEdgeIterator operator++(int){auto t=*this;++(*this);return t;}
        IncidentEdgeIterator &operator--() { if (i_ == 0) throw std::out_of_range("Iterator decrement past begin"); --i_; return *this; }
        IncidentEdgeIterator operator--(int){auto t=*this;--(*this);return t;}
        bool operator==(const IncidentEdgeIterator &o) const { return g_==o.g_ && center_==o.center_ && i_==o.i_; }
        bool operator!=(const IncidentEdgeIterator &o) const { return !(*this==o); }
    };

    class AdjacentVertexIterator {
        const Graph *g_;
        vertex_id center_;
        std::size_t i_;
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = vertex_id;
        using difference_type = std::ptrdiff_t;
        AdjacentVertexIterator(const Graph *g=nullptr, vertex_id center=0, std::size_t i=0) : g_(g), center_(center), i_(i) {}
        vertex_id operator*() const {
            if (!g_ || center_ >= g_->vertices_.size() || i_ >= g_->adj_[center_].size()) throw std::out_of_range("Invalid adjacent iterator");
            return g_->adj_[center_][i_];
        }
        AdjacentVertexIterator &operator++() { ++i_; return *this; }
        AdjacentVertexIterator operator++(int){auto t=*this;++(*this);return t;}
        AdjacentVertexIterator &operator--() { if (i_ == 0) throw std::out_of_range("Iterator decrement past begin"); --i_; return *this; }
        AdjacentVertexIterator operator--(int){auto t=*this;--(*this);return t;}
        bool operator==(const AdjacentVertexIterator &o) const { return g_==o.g_ && center_==o.center_ && i_==o.i_; }
        bool operator!=(const AdjacentVertexIterator &o) const { return !(*this==o); }
    };

    using const_vertex_iterator = VertexIterator;
    using const_edge_iterator = EdgeIterator;
    using reverse_vertex_iterator = std::reverse_iterator<VertexIterator>;
    using const_reverse_vertex_iterator = std::reverse_iterator<VertexIterator>;
    using reverse_edge_iterator = std::reverse_iterator<EdgeIterator>;
    using const_reverse_edge_iterator = std::reverse_iterator<EdgeIterator>;
    using reverse_incident_edge_iterator = std::reverse_iterator<IncidentEdgeIterator>;
    using const_reverse_incident_edge_iterator = std::reverse_iterator<IncidentEdgeIterator>;
    using reverse_adjacent_vertex_iterator = std::reverse_iterator<AdjacentVertexIterator>;
    using const_reverse_adjacent_vertex_iterator = std::reverse_iterator<AdjacentVertexIterator>;

    Graph() = default;
    Graph(const Graph &other) = default; // deep copy of vectors
    ~Graph() = default;

    Graph &operator=(const Graph &other) = default;
    void assignFrom(const Graph &other) { *this = other; }

    bool empty() const { return vertices_.empty(); }
    void clear() { vertices_.clear(); adj_.clear(); }

    bool hasVertex(vertex_id v) const { return v < vertices_.size(); }
    bool hasEdge(vertex_id u, vertex_id v) const {
        if (!hasVertex(u) || !hasVertex(v)) return false;
        const auto &a = adj_[u];
        return std::find(a.begin(), a.end(), v) != a.end();
    }

    std::size_t vertexCount() const { return vertices_.size(); }
    std::size_t edgeCount() const {
        std::size_t sum = 0;
        for (const auto &a : adj_) sum += a.size();
        return sum / 2;
    }

    std::size_t vertexDegree(vertex_id v) const { ensureVertex(v); return adj_[v].size(); }
    std::size_t edgeDegree(vertex_id u, vertex_id v) const {
        if (!hasEdge(u, v)) throw std::out_of_range("Edge does not exist");
        // Degree of an edge in a simple undirected graph: incident edges excluding itself.
        return vertexDegree(u) + vertexDegree(v) - 2;
    }

    vertex_id addVertex(const T &value) {
        vertices_.push_back(value);
        adj_.push_back({});
        return vertices_.size() - 1;
    }

    void addEdge(vertex_id u, vertex_id v) {
        ensureVertex(u); ensureVertex(v);
        if (hasEdge(u, v)) throw std::invalid_argument("Edge already exists");
        adj_[u].push_back(v);
        if (u != v) adj_[v].push_back(u);
    }

    void removeEdge(vertex_id u, vertex_id v) {
        if (!hasEdge(u, v)) throw std::out_of_range("Edge does not exist");
        removeEdgeInternal(u, v);
    }

    void removeVertex(vertex_id v) {
        ensureVertex(v);
        // remove all incident edges
        for (auto nbr : adj_[v]) {
            if (nbr == v) continue;
            auto &an = adj_[nbr];
            an.erase(std::remove(an.begin(), an.end(), v), an.end());
            for (auto &x : an) if (x > v) --x;
        }
        for (std::size_t i = 0; i < adj_.size(); ++i) {
            if (i == v) continue;
            for (auto &x : adj_[i]) if (x > v) --x;
        }
        vertices_.erase(vertices_.begin() + static_cast<std::ptrdiff_t>(v));
        adj_.erase(adj_.begin() + static_cast<std::ptrdiff_t>(v));
    }

    const T &vertexValue(vertex_id v) const { ensureVertex(v); return vertices_[v]; }
    T &vertexValue(vertex_id v) { ensureVertex(v); return vertices_[v]; }

    // Vertex iterators
    VertexIterator vertexBegin() const { return VertexIterator(this, 0); }
    VertexIterator vertexEnd() const { return VertexIterator(this, vertices_.size()); }
    const_vertex_iterator vertexCBegin() const { return vertexBegin(); }
    const_vertex_iterator vertexCEnd() const { return vertexEnd(); }
    reverse_vertex_iterator vertexRBegin() const { return reverse_vertex_iterator(vertexEnd()); }
    reverse_vertex_iterator vertexREnd() const { return reverse_vertex_iterator(vertexBegin()); }
    const_reverse_vertex_iterator vertexCRBegin() const { return vertexRBegin(); }
    const_reverse_vertex_iterator vertexCREnd() const { return vertexREnd(); }

    // Edge iterators (each undirected edge once)
    EdgeIterator edgeBegin() const { return EdgeIterator(this, 0, 0, false); }
    EdgeIterator edgeEnd() const { return EdgeIterator(this, 0, 0, true); }
    const_edge_iterator edgeCBegin() const { return edgeBegin(); }
    const_edge_iterator edgeCEnd() const { return edgeEnd(); }
    reverse_edge_iterator edgeRBegin() const { return reverse_edge_iterator(edgeEnd()); }
    reverse_edge_iterator edgeREnd() const { return reverse_edge_iterator(edgeBegin()); }
    const_reverse_edge_iterator edgeCRBegin() const { return edgeRBegin(); }
    const_reverse_edge_iterator edgeCREnd() const { return edgeREnd(); }

    // Incident edge iterators
    IncidentEdgeIterator incidentBegin(vertex_id v) const { ensureVertex(v); return IncidentEdgeIterator(this, v, 0); }
    IncidentEdgeIterator incidentEnd(vertex_id v) const { ensureVertex(v); return IncidentEdgeIterator(this, v, adj_[v].size()); }
    IncidentEdgeIterator incidentCBegin(vertex_id v) const { return incidentBegin(v); }
    IncidentEdgeIterator incidentCEnd(vertex_id v) const { return incidentEnd(v); }
    reverse_incident_edge_iterator incidentRBegin(vertex_id v) const { return reverse_incident_edge_iterator(incidentEnd(v)); }
    reverse_incident_edge_iterator incidentREnd(vertex_id v) const { return reverse_incident_edge_iterator(incidentBegin(v)); }
    const_reverse_incident_edge_iterator incidentCRBegin(vertex_id v) const { return incidentRBegin(v); }
    const_reverse_incident_edge_iterator incidentCREnd(vertex_id v) const { return incidentREnd(v); }

    // Adjacent vertex iterators
    AdjacentVertexIterator adjacentBegin(vertex_id v) const { ensureVertex(v); return AdjacentVertexIterator(this, v, 0); }
    AdjacentVertexIterator adjacentEnd(vertex_id v) const { ensureVertex(v); return AdjacentVertexIterator(this, v, adj_[v].size()); }
    AdjacentVertexIterator adjacentCBegin(vertex_id v) const { return adjacentBegin(v); }
    AdjacentVertexIterator adjacentCEnd(vertex_id v) const { return adjacentEnd(v); }
    reverse_adjacent_vertex_iterator adjacentRBegin(vertex_id v) const { return reverse_adjacent_vertex_iterator(adjacentEnd(v)); }
    reverse_adjacent_vertex_iterator adjacentREnd(vertex_id v) const { return reverse_adjacent_vertex_iterator(adjacentBegin(v)); }
    const_reverse_adjacent_vertex_iterator adjacentCRBegin(vertex_id v) const { return adjacentRBegin(v); }
    const_reverse_adjacent_vertex_iterator adjacentCREnd(vertex_id v) const { return adjacentREnd(v); }

    // Removal by iterators
    void removeVertex(VertexIterator it) { removeVertex(*it); }
    void removeEdge(EdgeIterator it) { auto e = *it; removeEdge(e.first, e.second); }

    bool operator==(const Graph &other) const {
        if (vertices_ != other.vertices_) return false;
        auto norm = [](std::vector<std::vector<vertex_id>> a){
            for (auto &v : a) std::sort(v.begin(), v.end());
            return a;
        };
        return norm(adj_) == norm(other.adj_);
    }
    bool operator!=(const Graph &other) const { return !(*this == other); }
    bool operator<(const Graph &other) const {
        if (vertices_ != other.vertices_) return vertices_ < other.vertices_;
        return edgeCount() < other.edgeCount();
    }
    bool operator>(const Graph &other) const { return other < *this; }
    bool operator<=(const Graph &other) const { return !(other < *this); }
    bool operator>=(const Graph &other) const { return !(*this < other); }
};

template <typename T>
std::ostream &operator<<(std::ostream &os, const Graph<T> &g) {
    os << "Vertices:";
    std::for_each(g.vertexBegin(), g.vertexEnd(), [&](auto v){
        os << " [" << v << ":" << g.vertexValue(v) << "]";
    });
    os << " | Edges:";
    std::for_each(g.edgeBegin(), g.edgeEnd(), [&](auto e){
        os << " (" << e.first << "-" << e.second << ")";
    });
    return os;
}
