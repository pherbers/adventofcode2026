#include "aoc.h"


template<class T>
Grid<T>::Grid(int sizeX, int sizeY, T fillvalue) {
    this->sizeX = sizeX;
    this->sizeY = sizeY;

    // init map
    _gridmap = new T[sizeX * sizeY];
    fill(fillvalue);
}

template<class T>
Grid<T>::Grid(int sizeX, int sizeY) {
    this->sizeX = sizeX;
    this->sizeY = sizeY;

    // init map
    _gridmap = new T[sizeX * sizeY];
    fill(0);
}

template<class T>
Grid<T>::Grid(std::istream *map) {
    std::string line;
    std::stringstream buffer;
    sizeX = 0;
    sizeY = 0;
    // read all into buffer
    while(getline(*map, line)){
        sizeX = std::max(sizeX, (int)line.length());
        sizeY++;
        buffer << line << std::endl;
    }
    _gridmap = new T[sizeX * sizeY];
    this->fill(0);
    int y = 0;
    while(getline(buffer, line)){
        for (int x = 0; x < line.size(); x++) {
            this->set(x, y, line.at(x));
        }
        y++;
    }
}

template<class T>
Grid<T>::~Grid() {
    delete _gridmap;
}

template<class T>
void Grid<T>::fill(T fillvalue) {
    // fill map
    for(int i = 0; i < sizeX * sizeY; i++) {
        _gridmap[i] = fillvalue;
    }
}

template<class T>
T Grid<T>::get(int x, int y) {
    if(x < 0 || x >= sizeX)
        return '.';
    if(y < 0 || y >= sizeY)
        return '.';
    return _gridmap[y * sizeX + x];
}

template<class T>
T Grid<T>::set(int x, int y, T val) {
    if(x < 0 || x >= sizeX)
        return '.';
    if(y < 0 || y >= sizeY)
        return '.';

    T prev = _gridmap[y * sizeX + x];
    _gridmap[y * sizeX + x] = val;
    return prev;
}

template class Grid<char>;
template class Grid<int>;

template<class T>
std::string Grid<T>::repr() {
    std::stringstream printmap;
    for(int y = 0; y < sizeY; y++) {
        for(int x = 0; x < sizeX; x++) {
            printmap << this->get(x,y) << (sizeX <= 80 ? " " : "");
        }
        printmap << std::endl;
    }
    return printmap.str();
}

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
