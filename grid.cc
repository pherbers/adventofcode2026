#include "aoc.h"
#include <queue>
#include <set>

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
Grid<T>::Grid(const Grid<T>& g) {
    this->sizeX = g.sizeX;
    this->sizeY = g.sizeY;

    // copy map
    _gridmap = new T[sizeX * sizeY];
    std::copy(g._gridmap, g._gridmap + sizeX * sizeY, _gridmap);

    this->oob = g.oob;
}

template<class T>
Grid<T>::Grid(const Grid<T>& g, int bx, int by, int sizeX, int sizeY) {
    this->sizeX = std::min(sizeX, g.sizeX - bx);
    this->sizeY = std::min(sizeY, g.sizeY - by);

    // copy map
    _gridmap = new T[this->sizeX * this->sizeY];

    for(int y = 0; y < sizeY; y++) {
        for(int x = 0; x < sizeX; x++) {
            _gridmap[y * sizeX + x] = g._gridmap[(y + by) * g.sizeX + (x + bx)];
        }
    }

    this->oob = g.oob;
}

template<class T>
Grid<T>::Grid(std::istream *map) {
    std::string line;
    std::stringstream buffer;
    sizeX = 0;
    sizeY = 0;
    // read all into buffer
    while(getline(*map, line)){
        if(line.length() == 0)
            break;
        sizeX = std::max(sizeX, (int)line.length());
        sizeY++;
        buffer << line << std::endl;
    }
    _gridmap = new T[sizeX * sizeY];
    this->fill(0);
    int y = 0;
    while(getline(buffer, line)){
        if(line.length() == 0)
            break;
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
        return oob;
    if(y < 0 || y >= sizeY)
        return oob;
    return _gridmap[y * sizeX + x];
}

template<class T>
T Grid<T>::set(int x, int y, T val) {
    if(x < 0 || x >= sizeX)
        return oob;
    if(y < 0 || y >= sizeY)
        return oob;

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
Vector2i Grid<T>::find(T val) {
    for(int y = 0; y < sizeY; y++) {
        for(int x = 0; x < sizeX; x++) {
            if(val == get(x, y)) {
                return Vector2i(x, y);
            }
        }
    }
    return Vector2i(-1, -1);
}

template<class T>
bool Grid<T>::find_path(Vector2i start, Vector2i end, std::vector<Vector2i> &out_path) {
    std::priority_queue<std::pair<int, Vector2i>> open = std::priority_queue<std::pair<int, Vector2i>>();
    std::set<Vector2i> closed = std::set<Vector2i>();
    std::map<Vector2i,std::pair<int, Vector2i>> pointback = std::map<Vector2i,std::pair<int, Vector2i>>();

    open.push(std::pair(0, start));

    while(!open.empty()) {
        auto p = open.top();
        int cdist = p.first;
        Vector2i cur = p.second;
        open.pop();
        closed.insert(cur);
        if(cur == end) {
            // path found
            // reconstructing...
            out_path = std::vector<Vector2i>();
            auto ret = end;
            while(ret != start) {
                out_path.push_back(ret);
                ret = pointback[ret].second;
            }
            out_path.push_back(start);
            std::reverse(out_path.begin(), out_path.end());
            return true;
        }
        for(auto e: {
            Vector2i(cur.x - 1, cur.y),
            Vector2i(cur.x + 1, cur.y),
            Vector2i(cur.x, cur.y - 1),
            Vector2i(cur.x, cur.y + 1)
        }) {
            if(closed.contains(e))
                continue;
            if(get(e.x, e.y) == oob)
                continue;
            int ndist = cdist;
            if(pointback.contains(e)) {
                if(pointback[e].first > ndist) {
                    pointback[e] = std::pair(ndist, cur);
                }
            } else {
                pointback[e] = std::pair(ndist, cur);
            }
            open.push(std::pair(cdist + 1, e));
        }
    }
    return false;
}


// init templates
template class Grid<char>;
template class Grid<int>;
