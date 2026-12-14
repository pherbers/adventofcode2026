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

class Vector2i {
    public:
    int x, y;
    Vector2i() {
        this->x = 0; this->y = 0;
    }
    Vector2i(int x, int y) {
        this->x = x; this->y = y;
    }
    friend Vector2i operator+(Vector2i lhs, const Vector2i rhs) {
        return Vector2i(lhs.x + rhs.x, lhs.y + rhs.y);
    }
    friend Vector2i operator-(Vector2i lhs, const Vector2i rhs) {
        return Vector2i(lhs.x - rhs.x, lhs.y - rhs.y);
    }
    friend Vector2i operator*(Vector2i lhs, const int rhs) {
        return Vector2i(lhs.x * rhs, lhs.y * rhs);
    }
    friend Vector2i operator/(Vector2i lhs, const int rhs) {
        return Vector2i(lhs.x / rhs, lhs.y / rhs);
    }
    friend bool operator==(const Vector2i lhs, const Vector2i rhs) {
        return lhs.x  == rhs.x and lhs.y == rhs.y;
    }
    friend bool operator<(const Vector2i lhs, const Vector2i rhs) {
        return lhs.x  == rhs.x ? lhs.y < rhs.y : lhs.x < rhs.x;
    }
    friend bool operator> (const Vector2i& lhs, const Vector2i& rhs) { return rhs < lhs; }
    friend bool operator<=(const Vector2i& lhs, const Vector2i& rhs) { return !(lhs > rhs); }
    friend bool operator>=(const Vector2i& lhs, const Vector2i& rhs) { return !(lhs < rhs); }
};

template <class T>
class Grid {
public:
    int sizeX;
    int sizeY;
    T oob = '.';
private:
    T* _gridmap;

public:
    // Create a grid filled with fillvalue
    Grid(int sizeX, int sizeY, T fillvalue);

    // Create a grid filled with '.'
    Grid(int sizeX, int sizeY);

    // Create a grid from puzzle input
    Grid(std::istream *map);

    // Copy constructor
    Grid(const Grid& g);

    // Slice from other grid
    Grid(const Grid& g, int x, int y, int sizeX, int sizeY);

    // Deconstrucct
    ~Grid();

    // Fill the grid with a value
    void fill(T fillvalue);

    // Get a grid value
    T get(int x, int y);

    // Set a grid value
    T set(int x, int y, T val);

    // Slow search through the grid
    Vector2i find(T val);

    // Rotates the grid by 90 degrees
    void rot90();

    // Flips x and y axis
    void flip();

    // Get a string representation of the grid for printing
    std::string repr();

    // Find a path from start to end
    bool find_path(Vector2i start, Vector2i end, std::vector<Vector2i> &out_path);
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
