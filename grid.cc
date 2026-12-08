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

template<class T>
void Grid<T>::rot90() {
    T* buffer = new T[sizeX * sizeY];
    for(int y = 0; y < sizeY; y++) {
        for(int x = 0; x < sizeX; x++) {
            buffer[x * sizeY + (sizeY - y - 1)] = _gridmap[y * sizeX + x];
        }
    }
    delete _gridmap;
    _gridmap = buffer;
}

template<class T>
void Grid<T>::flip() {
    T* buffer = new T[sizeX * sizeY];
    for(int y = 0; y < sizeY; y++) {
        for(int x = 0; x < sizeX; x++) {
            buffer[y * sizeX + x] = _gridmap[x * sizeY + y];
        }
    }
    delete _gridmap;
    _gridmap = buffer;
}

template<class T>
std::pair<int, int> Grid<T>::find(T val) {
    for(int y = 0; y < sizeY; y++) {
        for(int x = 0; x < sizeX; x++) {
            if(val == get(x, y)) {
                return std::pair<int, int>(x, y);
            }
        }
    }
    return std::pair<int, int>(-1, -1);
}


// init templates
template class Grid<char>;
template class Grid<int>;
