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

class Graph {
public:
    std::map<int, std::vector<int>*> edges = std::map<int, std::vector<int>*>();

    Graph();

    void add_edge(int node_a, int node_b);


    std::vector<int>* get_edges(int node);


    bool has_edge(int node_a, int node_b);

    // Number of connected Edges
    int degree(int node);
};
