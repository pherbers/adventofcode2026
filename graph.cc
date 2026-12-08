#include "aoc.h"

Graph::Graph() {}


void Graph::add_edge(int node_a, int node_b) {
    if(!edges.contains(node_a)) {
        edges[node_a] = new std::vector<int>();
    }
    edges[node_a]->push_back(node_b);

    if(!edges.contains(node_b)) {
        edges[node_b] = new std::vector<int>();
    }
    edges[node_b]->push_back(node_a);
}



std::vector<int>* Graph::get_edges(int node) {
    return edges[node];
}

bool Graph::has_edge(int node_a, int node_b) {
    if(edges.contains(node_a))
        for(auto node : *edges[node_a]) {
            if(node_b == node)
                return true;
        }
    return false;
}
int Graph::degree(int node) {
    if(!edges.contains(node))
        return 0;
    return edges[node]->size();
}
