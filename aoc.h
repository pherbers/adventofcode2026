#include <iostream>
#include <fstream>
#include <format>

#include <cstring>
#include <filesystem>

#include <format>
#include <algorithm>
#include <istream>
#include <map>
#include <string>
#include <vector>
#include <sstream>

namespace fs = std::filesystem;


class Grid {
public:
    int sizeX;
    int sizeY;
private:
    char* _gridmap;

public:
    // Create a grid filled with fillvalue
    Grid(int sizeX, int sizeY, char fillvalue);

    // Create a grid filled with '.'
    Grid(int sizeX, int sizeY);

    // Create a grid from puzzle input
    Grid(std::istream *map);

    // Deconstrucct
    ~Grid();

    // Fill the grid with a value
    void fill(char fillvalue);

    // Get a grid value
    char get(int x, int y);

    // Set a grid value
    char set(int x, int y, char val);

    // Get a string representation of the grid for printing
    std::string repr();
};
