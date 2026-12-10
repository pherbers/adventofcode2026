#include "aoc.h"
#include <queue>
#include <set>
#include <vector>

template <class T>
Graph<T>::Graph() {}

template <class T>
void Graph<T>::add_edge(const T node_a, const T node_b, const bool bidirectional) {
    if(!edges.contains(node_a)) {
        edges[node_a] = new std::vector<T>();
    }
    edges[node_a]->push_back(node_b);

    if(bidirectional) {
        if(!edges.contains(node_b)) {
            edges[node_b] = new std::vector<T>();
        }
        edges[node_b]->push_back(node_a);
    }
}

template <class T>
std::vector<T>* Graph<T>::get_edges(const T node) {
    return edges[node];
}

template <class T>
bool Graph<T>::has_edge(const T node_a, const T node_b) {
    if(edges.contains(node_a))
        for(auto node : *edges[node_a]) {
            if(node_b == node)
                return true;
        }
    return false;
}

template <class T>
int Graph<T>::degree(const T node) {
    if(!edges.contains(node))
        return 0;
    return edges[node]->size();
}

template <class T>
bool Graph<T>::find_path_bfs(const T node_a, const T node_b, std::vector<T> &out_path) {
    std::queue<T> open = std::queue<T>();
    std::set<T> closed = std::set<T>();
    std::map<T,T> pointback = std::map<T,T>();

    open.push(node_a);

    while(!open.empty()) {
        auto cur = open.front();
        open.pop();
        if(cur == node_b) {
            // path found
            // reconstructing...
            out_path = std::vector<T>();
            auto ret = node_b;
            while(ret != node_a) {
                out_path.push_back(ret);
                ret = pointback[ret];
            }
            out_path.push_back(node_a);
            std::reverse(out_path.begin(), out_path.end());
            return true;
        }
        for(auto e: *get_edges(cur)) {
            if(closed.contains(e))
                continue;
            open.push(e);
            pointback[e] = cur;
        }
    }
    return false;
}


template class Graph<int>;
template class Graph<std::string>;
