#include <iostream>
#include <fstream>
#include <format>

#include <cstring>
#include <filesystem>

#include <format>
#include <algorithm>
#include <istream>
#include <iterator>
#include <map>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>

namespace fs = std::filesystem;

template <class T>
class Grid {
public:
    int sizeX;
    int sizeY;
private:
    T* _gridmap;

public:
    // Create a grid filled with fillvalue
    Grid(int sizeX, int sizeY, T fillvalue);

    // Create a grid filled with '.'
    Grid(int sizeX, int sizeY);

    // Create a grid from puzzle input
    Grid(std::istream *map);

    // Deconstrucct
    ~Grid();

    // Fill the grid with a value
    void fill(T fillvalue);

    // Get a grid value
    T get(int x, int y);

    // Set a grid value
    T set(int x, int y, T val);

    // Slow search through the grid
    std::pair<int, int> find(T val);

    // Rotates the grid by 90 degrees
    void rot90();

    // Flips x and y axis
    void flip();

    // Get a string representation of the grid for printing
    std::string repr();
};

template <class T>
class Graph {
public:
    std::map<T, std::vector<T>*> edges = std::map<T, std::vector<T>*>();

    Graph();

    void add_edge(const T node_a, const T node_b, const bool bidirectional=true);


    std::vector<T>* get_edges(const T node);


    bool has_edge(const T node_a, const T node_b);

    // Number of connected Edges
    int degree(const T node);


    bool find_path_bfs(const T node_a, const T node_b, std::vector<T> &out_path);
};
