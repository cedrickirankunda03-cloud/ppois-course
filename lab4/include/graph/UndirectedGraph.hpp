#ifndef UNDIRECTED_GRAPH_HPP
#define UNDIRECTED_GRAPH_HPP

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <map>
#include <memory>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

template <typename T>
class UndirectedGraph {
public:
    using Vertex = T;
    using Edge = std::pair<T, T>;

private:
    std::map<T, std::set<T>> adjacency_;

    std::vector<Edge> collectEdges() const {
        std::vector<Edge> result;

        for (const auto& vertex : adjacency_) {
            for (const auto& neighbor : vertex.second) {
                if (vertex.first < neighbor) {
                    result.emplace_back(vertex.first, neighbor);
                }
            }
        }

        return result;
    }

    std::vector<T> collectAdjacent(const T& value) const {
        auto position = adjacency_.find(value);

        if (position == adjacency_.end()) {
            throw std::invalid_argument("Vertex does not exist.");
        }

        return std::vector<T>(
            position->second.begin(), position->second.end());
    }

    std::vector<Edge> collectIncident(const T& value) const {
        const auto neighbors = collectAdjacent(value);
        std::vector<Edge> result;

        for (const auto& neighbor : neighbors) {
            result.emplace_back(value, neighbor);
        }

        return result;
    }

public:
    template <bool IsConst>
    class BasicVertexIterator {
        using MapIterator = std::conditional_t<
            IsConst,
            typename std::map<T, std::set<T>>::const_iterator,
            typename std::map<T, std::set<T>>::iterator>;

        MapIterator current_;

        explicit BasicVertexIterator(MapIterator position)
            : current_(position) {}

        friend class UndirectedGraph<T>;

    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

        BasicVertexIterator() = default;

        reference operator*() const { return current_->first; }
        pointer operator->() const { return &(current_->first); }

        BasicVertexIterator& operator++() {
            ++current_;
            return *this;
        }

        BasicVertexIterator operator++(int) {
            auto copy = *this;
            ++(*this);
            return copy;
        }

        BasicVertexIterator& operator--() {
            --current_;
            return *this;
        }

        BasicVertexIterator operator--(int) {
            auto copy = *this;
            --(*this);
            return copy;
        }

        template <bool OtherConst>
        bool operator==(
            const BasicVertexIterator<OtherConst>& other) const {
            return current_ == other.current_;
        }

        template <bool OtherConst>
        bool operator!=(
            const BasicVertexIterator<OtherConst>& other) const {
            return !(*this == other);
        }
    };

    template <typename Value, bool IsConst>
    class BasicSnapshotIterator {
        const UndirectedGraph* owner_ = nullptr;
        std::shared_ptr<std::vector<Value>> values_;
        std::size_t index_ = 0;

        BasicSnapshotIterator(
            const UndirectedGraph* owner,
            std::vector<Value> values,
            std::size_t index)
            : owner_(owner),
              values_(std::make_shared<std::vector<Value>>(std::move(values))),
              index_(index) {}

        friend class UndirectedGraph<T>;

    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = Value;
        using difference_type = std::ptrdiff_t;
        using pointer = const Value*;
        using reference = const Value&;

        BasicSnapshotIterator() = default;

        reference operator*() const { return (*values_)[index_]; }
        pointer operator->() const { return &(*values_)[index_]; }

        BasicSnapshotIterator& operator++() {
            ++index_;
            return *this;
        }

        BasicSnapshotIterator operator++(int) {
            auto copy = *this;
            ++(*this);
            return copy;
        }

        BasicSnapshotIterator& operator--() {
            --index_;
            return *this;
        }

        BasicSnapshotIterator operator--(int) {
            auto copy = *this;
            --(*this);
            return copy;
        }

        template <bool OtherConst>
        bool operator==(
            const BasicSnapshotIterator<Value, OtherConst>& other) const {
            return owner_ == other.owner_ && index_ == other.index_;
        }

        template <bool OtherConst>
        bool operator!=(
            const BasicSnapshotIterator<Value, OtherConst>& other) const {
            return !(*this == other);
        }
    };

    using iterator = BasicVertexIterator<false>;
    using const_iterator = BasicVertexIterator<true>;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;

    using edge_iterator = BasicSnapshotIterator<Edge, false>;
    using const_edge_iterator = BasicSnapshotIterator<Edge, true>;
    using edge_reverse_iterator = std::reverse_iterator<edge_iterator>;
    using const_edge_reverse_iterator =
        std::reverse_iterator<const_edge_iterator>;

    using adjacent_iterator = BasicSnapshotIterator<T, false>;
    using const_adjacent_iterator = BasicSnapshotIterator<T, true>;
    using adjacent_reverse_iterator =
        std::reverse_iterator<adjacent_iterator>;
    using const_adjacent_reverse_iterator =
        std::reverse_iterator<const_adjacent_iterator>;

    using incident_iterator = BasicSnapshotIterator<Edge, false>;
    using const_incident_iterator = BasicSnapshotIterator<Edge, true>;
    using incident_reverse_iterator =
        std::reverse_iterator<incident_iterator>;
    using const_incident_reverse_iterator =
        std::reverse_iterator<const_incident_iterator>;

    UndirectedGraph() = default;
    UndirectedGraph(const UndirectedGraph&) = default;
    UndirectedGraph& operator=(const UndirectedGraph&) = default;
    ~UndirectedGraph() = default;

    bool empty() const {
        return adjacency_.empty();
    }

    void clear() {
        adjacency_.clear();
    }

    std::size_t vertexCount() const {
        return adjacency_.size();
    }

    std::size_t edgeCount() const {
        std::size_t count = 0;

        for (const auto& vertex : adjacency_) {
            count += vertex.second.size();
        }

        return count / 2;
    }

    bool containsVertex(const T& value) const {
        return adjacency_.find(value) != adjacency_.end();
    }

    void addVertex(const T& value) {
        adjacency_.try_emplace(value);
    }

    void removeVertex(const T& value) {
        auto position = adjacency_.find(value);

        if (position == adjacency_.end()) {
            throw std::invalid_argument("Vertex does not exist.");
        }

        for (auto& vertex : adjacency_) {
            vertex.second.erase(value);
        }

        adjacency_.erase(position);
    }

    iterator removeVertex(iterator position) {
        if (position == end()) {
            throw std::invalid_argument("Invalid vertex iterator.");
        }

        auto next = position.current_;
        const T value = next->first;
        ++next;

        removeVertex(value);
        return iterator(next);
    }

    void addEdge(const T& first, const T& second) {
        if (!containsVertex(first) || !containsVertex(second)) {
            throw std::invalid_argument("Both vertices must exist.");
        }

        if (first == second) {
            throw std::invalid_argument("Self-loops are not supported.");
        }

        adjacency_[first].insert(second);
        adjacency_[second].insert(first);
    }

    void removeEdge(const T& first, const T& second) {
        if (!hasEdge(first, second)) {
            throw std::invalid_argument("Edge does not exist.");
        }

        adjacency_[first].erase(second);
        adjacency_[second].erase(first);
    }

    edge_iterator removeEdge(edge_iterator position) {
        if (position.owner_ != this ||
            position.index_ >= position.values_->size()) {
            throw std::invalid_argument("Invalid edge iterator.");
        }

        const std::size_t nextIndex = position.index_;
        const Edge selected = *position;

        removeEdge(selected.first, selected.second);

        auto updated = collectEdges();
        const std::size_t safeIndex =
            std::min(nextIndex, updated.size());

        return edge_iterator(this, std::move(updated), safeIndex);
    }

    bool hasEdge(const T& first, const T& second) const {
        auto position = adjacency_.find(first);

        return position != adjacency_.end() &&
               position->second.count(second) > 0;
    }

    std::size_t degree(const T& value) const {
        auto position = adjacency_.find(value);

        if (position == adjacency_.end()) {
            throw std::invalid_argument("Vertex does not exist.");
        }

        return position->second.size();
    }

    std::size_t degree(const Edge& edge) const {
        if (!hasEdge(edge.first, edge.second)) {
            throw std::invalid_argument("Edge does not exist.");
        }

        return 2;
    }

    iterator begin() { return iterator(adjacency_.begin()); }
    iterator end() { return iterator(adjacency_.end()); }

    const_iterator begin() const { return cbegin(); }
    const_iterator end() const { return cend(); }

    const_iterator cbegin() const {
        return const_iterator(adjacency_.cbegin());
    }

    const_iterator cend() const {
        return const_iterator(adjacency_.cend());
    }

    reverse_iterator rbegin() {
        return reverse_iterator(end());
    }

    reverse_iterator rend() {
        return reverse_iterator(begin());
    }

    const_reverse_iterator rbegin() const {
        return const_reverse_iterator(end());
    }

    const_reverse_iterator rend() const {
        return const_reverse_iterator(begin());
    }

    const_reverse_iterator crbegin() const {
        return const_reverse_iterator(cend());
    }

    const_reverse_iterator crend() const {
        return const_reverse_iterator(cbegin());
    }

    std::vector<Edge> edges() const {
        return collectEdges();
    }

    edge_iterator edgesBegin() {
        return edge_iterator(this, collectEdges(), 0);
    }

    edge_iterator edgesEnd() {
        auto values = collectEdges();
        return edge_iterator(this, values, values.size());
    }

    const_edge_iterator edgesBegin() const {
        return const_edge_iterator(this, collectEdges(), 0);
    }

    const_edge_iterator edgesEnd() const {
        auto values = collectEdges();
        return const_edge_iterator(this, values, values.size());
    }

    const_edge_iterator cEdgesBegin() const {
        return edgesBegin();
    }

    const_edge_iterator cEdgesEnd() const {
        return edgesEnd();
    }

    edge_reverse_iterator edgesRBegin() {
        return edge_reverse_iterator(edgesEnd());
    }

    edge_reverse_iterator edgesREnd() {
        return edge_reverse_iterator(edgesBegin());
    }

    const_edge_reverse_iterator edgesRBegin() const {
        return const_edge_reverse_iterator(edgesEnd());
    }

    const_edge_reverse_iterator edgesREnd() const {
        return const_edge_reverse_iterator(edgesBegin());
    }

    const_edge_reverse_iterator cEdgesRBegin() const {
        return const_edge_reverse_iterator(cEdgesEnd());
    }

    const_edge_reverse_iterator cEdgesREnd() const {
        return const_edge_reverse_iterator(cEdgesBegin());
    }

    std::vector<T> adjacentVertices(const T& value) const {
        return collectAdjacent(value);
    }

    adjacent_iterator adjacentBegin(const T& value) {
        return adjacent_iterator(this, collectAdjacent(value), 0);
    }

    adjacent_iterator adjacentEnd(const T& value) {
        auto values = collectAdjacent(value);
        return adjacent_iterator(this, values, values.size());
    }

    const_adjacent_iterator adjacentBegin(const T& value) const {
        return const_adjacent_iterator(this, collectAdjacent(value), 0);
    }

    const_adjacent_iterator adjacentEnd(const T& value) const {
        auto values = collectAdjacent(value);
        return const_adjacent_iterator(this, values, values.size());
    }

    const_adjacent_iterator cAdjacentBegin(const T& value) const {
        return adjacentBegin(value);
    }

    const_adjacent_iterator cAdjacentEnd(const T& value) const {
        return adjacentEnd(value);
    }

    adjacent_reverse_iterator adjacentRBegin(const T& value) {
        return adjacent_reverse_iterator(adjacentEnd(value));
    }

    adjacent_reverse_iterator adjacentREnd(const T& value) {
        return adjacent_reverse_iterator(adjacentBegin(value));
    }

    const_adjacent_reverse_iterator adjacentRBegin(
        const T& value) const {
        return const_adjacent_reverse_iterator(adjacentEnd(value));
    }

    const_adjacent_reverse_iterator adjacentREnd(
        const T& value) const {
        return const_adjacent_reverse_iterator(adjacentBegin(value));
    }

    const_adjacent_reverse_iterator cAdjacentRBegin(
        const T& value) const {
        return const_adjacent_reverse_iterator(cAdjacentEnd(value));
    }

    const_adjacent_reverse_iterator cAdjacentREnd(
        const T& value) const {
        return const_adjacent_reverse_iterator(cAdjacentBegin(value));
    }

    std::vector<Edge> incidentEdges(const T& value) const {
        return collectIncident(value);
    }

    incident_iterator incidentBegin(const T& value) {
        return incident_iterator(this, collectIncident(value), 0);
    }

    incident_iterator incidentEnd(const T& value) {
        auto values = collectIncident(value);
        return incident_iterator(this, values, values.size());
    }

    const_incident_iterator incidentBegin(const T& value) const {
        return const_incident_iterator(this, collectIncident(value), 0);
    }

    const_incident_iterator incidentEnd(const T& value) const {
        auto values = collectIncident(value);
        return const_incident_iterator(this, values, values.size());
    }

    const_incident_iterator cIncidentBegin(const T& value) const {
        return incidentBegin(value);
    }

    const_incident_iterator cIncidentEnd(const T& value) const {
        return incidentEnd(value);
    }

    incident_reverse_iterator incidentRBegin(const T& value) {
        return incident_reverse_iterator(incidentEnd(value));
    }

    incident_reverse_iterator incidentREnd(const T& value) {
        return incident_reverse_iterator(incidentBegin(value));
    }

    const_incident_reverse_iterator incidentRBegin(
        const T& value) const {
        return const_incident_reverse_iterator(incidentEnd(value));
    }

    const_incident_reverse_iterator incidentREnd(
        const T& value) const {
        return const_incident_reverse_iterator(incidentBegin(value));
    }

    const_incident_reverse_iterator cIncidentRBegin(
        const T& value) const {
        return const_incident_reverse_iterator(cIncidentEnd(value));
    }

    const_incident_reverse_iterator cIncidentREnd(
        const T& value) const {
        return const_incident_reverse_iterator(cIncidentBegin(value));
    }

    void removeEdgeAt(std::size_t index) {
        const auto allEdges = edges();

        if (index >= allEdges.size()) {
            throw std::out_of_range("Invalid edge index.");
        }

        removeEdge(allEdges[index].first, allEdges[index].second);
    }

    bool operator==(const UndirectedGraph& other) const {
        return adjacency_ == other.adjacency_;
    }

    bool operator!=(const UndirectedGraph& other) const {
        return !(*this == other);
    }

    bool operator<(const UndirectedGraph& other) const {
        return adjacency_ < other.adjacency_;
    }

    bool operator>(const UndirectedGraph& other) const {
        return other < *this;
    }

    bool operator<=(const UndirectedGraph& other) const {
        return !(other < *this);
    }

    bool operator>=(const UndirectedGraph& other) const {
        return !(*this < other);
    }

    std::string toString() const {
        std::ostringstream output;

        for (auto vertex = cbegin(); vertex != cend(); ++vertex) {
            output << *vertex << ": ";

            bool first = true;
            auto neighbor = cAdjacentBegin(*vertex);
            const auto neighborEnd = cAdjacentEnd(*vertex);

            for (; neighbor != neighborEnd; ++neighbor) {
                if (!first) {
                    output << ", ";
                }

                output << *neighbor;
                first = false;
            }

            output << '\n';
        }

        return output.str();
    }
};

#endif





