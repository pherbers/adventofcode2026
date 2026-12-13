#include "aoc.h"
#include <cmath>
#include <map>
#include <queue>
#include <regex>
#include <sstream>
#include <string>
#include <vector>

#define DAY 9

using namespace std;

static const int CONNR = 0x00001;
static const int CONNL = 0x00010;
static const int CONNU = 0x00100;
static const int CONND = 0x01000;
static const int BLOCKR = 0x10000;
static const int BLOCKL = 0x100000;
static const int BLOCKU = 0x1000000;
static const int BLOCKD = 0x10000000;

int get_conn(char c) {
    switch(c) {
        case '.':
            return 0;
        case 'L':
            return CONNR | CONNU | BLOCKL | BLOCKD;
        case 'F':
            return CONNR | CONND | BLOCKL | BLOCKU;
        case '7':
            return CONNL | CONND | BLOCKR | BLOCKU;
        case 'J':
            return CONNL | CONNU | BLOCKR | BLOCKD;
        case '|':
            return CONNU | CONND | BLOCKL | BLOCKR;
        case '-':
            return CONNL | CONNR | BLOCKU | BLOCKD;
        default:
            return BLOCKL | BLOCKR | BLOCKU | BLOCKD;
    }
}

bool fix_char(Grid<char>* g, int x, int y) {
    char c = g->get(x, y);
    if(c != '.') {
        return false;
    }
    // check the nieghborhood
    char l = g->get(x - 1, y);
    char r = g->get(x + 1, y);
    char u = g->get(x, y - 1);
    char d = g->get(x, y + 1);

    // case '|'
    if(
        (get_conn(u) & CONND and get_conn(d) & CONNU) or  // connects up & down
        (get_conn(l) & BLOCKR and get_conn(r) & BLOCKL)  // left and right are blocked
    ) {
        g->set(x, y, '|');
        return true;
    }
    // case '-'
    if(
        (get_conn(l) & CONNR and get_conn(r) & CONNL) or  // analogue to above
        (get_conn(u) & BLOCKD and get_conn(d) & BLOCKU)
    ) {
        g->set(x, y, '-');
        return true;
    }
    // case L
    if(
        (get_conn(u) & CONND and get_conn(r) & CONNL) or  // analogue to above
        (get_conn(d) & BLOCKU and get_conn(l) & BLOCKR)
    ) {
        g->set(x, y, 'L');
        return true;
    }
    // case F
    if(
        (get_conn(d) & CONNU and get_conn(r) & CONNL) or  // analogue to above
        (get_conn(u) & BLOCKD and get_conn(l) & BLOCKR)
    ) {
        g->set(x, y, 'F');
        return true;
    }
    // case 7
    if(
        (get_conn(d) & CONNU and get_conn(l) & CONNR) or  // analogue to above
        (get_conn(u) & BLOCKD and get_conn(r) & BLOCKL)
    ) {
        g->set(x, y, '7');
        return true;
    }
    // case J
    if(
        (get_conn(u) & CONND and get_conn(l) & CONNR) or  // analogue to above
        (get_conn(d) & BLOCKU and get_conn(r) & BLOCKL)
    ) {
        g->set(x, y, 'J');
        return true;
    }

    return false;
}

long grid_printtime(Grid<char> *g) {
    long val = 0;
    for(int y = 0; y < g->sizeY; y++) {
        for(int x = 0; x < g->sizeX; x++) {
        int v = 0;
        switch(g-> get(x, y)) {
            case '|': v = 2; break;
            case '-': v = 3; break;
            case 'F': v = 5; break;
            case '7': v = 7; break;
            case 'L': v = 11; break;
            case 'J': v = 13; break;
        }
            val += v * (1 + y + x * 1000);
        }
    }
    return val;
}

void run_day(std::ifstream *infile) {
    Grid<char>* g = new Grid<char>(infile);
    g->oob = '#';
    bool changed = true;
    while(changed) {
        changed = false;
        for(int y = 0; y < g->sizeY; y++) {
            for(int x = 0; x < g->sizeX; x++) {
                changed |= fix_char(g, x, y);
            }
        }
        cout << g->repr() << endl;
    }

    cout << "Done." << endl;
    cout << "Grid takes " << grid_printtime(g) << " Microseconds to print." << endl;
}

int main(int argc, char *argv[]) {
    std::cout << "AOC Day " << DAY << std::endl;
    std::cout << "==========" << std::endl;

    string runtype = "test";

    if(argc > 1) {
        if (strcmp(argv[1], "full") == 0)
            runtype = argv[1];
    }

    std::ifstream infile;
    fs::path basepath = "res";
    auto filepath = basepath / (std::format("day{:02d}_{}.txt", DAY, runtype));
    infile.open (filepath);

    if(!infile.is_open()) {
        cout << "Cannot read file " << filepath << endl;
        return 0;
    }

    run_day(&infile);

    infile.close();
    return 0;
}
