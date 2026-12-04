#include "aoc.h"


Grid::Grid(int sizeX, int sizeY, char fillvalue) {
    this->sizeX = sizeX;
    this->sizeY = sizeY;

    // init map
    _gridmap = new char[sizeX * sizeY];
    fill(fillvalue);
}

Grid::Grid(int sizeX, int sizeY) {
    this->sizeX = sizeX;
    this->sizeY = sizeY;

    // init map
    _gridmap = new char[sizeX * sizeY];
    fill('.');
}

Grid::Grid(std::istream *map) {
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
    _gridmap = new char[sizeX * sizeY];
    this->fill('x');
    int y = 0;
    while(getline(buffer, line)){
        for (int x = 0; x < line.size(); x++) {
            this->set(x, y, line.at(x));
        }
        y++;
    }
}

Grid::~Grid() {
    delete _gridmap;
}

void Grid::fill(char fillvalue) {
    // fill map
    for(int i = 0; i < sizeX * sizeY; i++) {
        _gridmap[i] = fillvalue;
    }
}

char Grid::get(int x, int y) {
    if(x < 0 || x >= sizeX)
        return '.';
    if(y < 0 || y >= sizeY)
        return '.';
    return _gridmap[y * sizeX + x];
}

char Grid::set(int x, int y, char val) {
    if(x < 0 || x >= sizeX)
        return '.';
    if(y < 0 || y >= sizeY)
        return '.';

    char prev = _gridmap[y * sizeX + x];
    _gridmap[y * sizeX + x] = val;
    return prev;
}

std::string Grid::repr() {
    std::stringstream printmap;
    for(int y = 0; y < sizeY; y++) {
        for(int x = 0; x < sizeX; x++) {
            printmap << this->get(x,y) << (sizeX <= 80 ? " " : "");
        }
        printmap << std::endl;
    }
    return printmap.str();
}
