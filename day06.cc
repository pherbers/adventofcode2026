#include "aoc.h"
#include <cmath>
#include <cstdio>
#include <functional>
#include <ios>
#include <map>
#include <numbers>
#include <queue>
#include <regex>
#include <sstream>
#include <string>
#include <vector>

#define DAY 6

using namespace std;


void check_grid(Grid<int> &g) {
    int offset_x, offset_y;
    auto pos1 = g.find(1);
    offset_x = 47 - pos1.first;
    offset_y = 30 - pos1.second;
    if( g.get(47 - offset_x, 30 - offset_y) == 1 &&
        g.get(29 - offset_x, 59 - offset_y) == 2 &&
        g.get(56 - offset_x, 35 - offset_y) ==3
    ) {
        auto pos = g.find(1);
        cout << "1 found at (" << pos.first + offset_x << ", " << pos.second + offset_y << ")" << endl;
        pos = g.find(2);
        cout << "2 found at (" << pos.first + offset_x << ", " << pos.second + offset_y << ")" << endl;
        pos = g.find(3);
        cout << "3 found at (" << pos.first + offset_x << ", " << pos.second + offset_y << ")" << endl;
        auto pos2026 =  g.find(2026);
        cout << "2026 found at (" << pos2026.first + offset_x << ", " << pos2026.second + offset_y << ")" << endl;
    }
}

void run_day(std::ifstream *infile) {

    Graph g;

    // Read file into graph
    regex line_re = regex("^(\\d+)-([\\d,]+)$");
    smatch match;

    string line;


    while(getline(*infile, line))
    {
        cout << line << endl;
        if(regex_match(line, match, line_re)) {
            int node_a = stoi(match[1]);
            string node_bs;
            stringstream sline = stringstream(match[2]);
            while(getline(sline, node_bs, ',')) {
                g.add_edge(node_a, stoi(node_bs));
            }
        }
    }

    int n_nodes = g.edges.size();
    int grid_size = sqrt(n_nodes);
    cout << n_nodes << " nodes read" << endl;
    cout << "Initializing grid with size "  << grid_size << "x" << grid_size << endl;

    Grid<int> grid(grid_size, grid_size);

    grid.fill(-1);

    map<int, bool> closed = map<int, bool>();

    // find corner
    for(const auto &[key, val]: g.edges) {
        int degree = val->size();
        if(degree == 2) {
            // corner found
            grid.set(0, 0, key);
            closed[key] = true;
            break;
        }
    }

    // do the left column
    for(int y = 1; y < grid_size; y++) {
        int above = grid.get(0, y - 1);
        auto cons = g.get_edges(above);
        // look for the other edge
        for(auto c: *cons) {
            if(g.degree(c) <= 3) {
                if(closed.contains(c))
                    continue;
                grid.set(0, y, c);
                closed[c] = true;
                break;
            }
        }
    }

    // do the top row
    for(int x = 1; x < grid_size; x++) {
        int left = grid.get(x-1, 0);
        auto cons = g.get_edges(left);
        // look for the other edge
        for(auto c: *cons) {
            if(g.degree(c) <= 3) {
                if(closed.contains(c))
                    continue;
                grid.set(x, 0, c);
                closed[c] = true;
                break;
            }
        }
    }

    // do the inside
    for(int y = 1; y < grid_size; y++) {
        for(int x = 1; x < grid_size; x++) {
            int above = grid.get(x, y - 1);
            int left = grid.get(x - 1, y);
            auto cleft = g.get_edges(left);
            auto ctop = g.get_edges(above);

            // shake hands
            for(auto c1: *ctop) {
                if(closed.contains(c1))
                    continue;
                for(auto c2: *cleft) {
                    if(closed.contains(c2))
                        continue;
                    if(c1 == c2) {
                        grid.set(x, y, c1);
                        closed[c1] = true;
                        goto arigato_mr_roboto;
                    }
                }
            }
            arigato_mr_roboto:
        }
    }

    cout << grid.repr() << endl;

    cout << "Center point: " << grid.get(grid_size / 2, grid_size / 2) << endl;

    check_grid(grid);
    grid.rot90();
    cout << "Rotating..." << endl;
    check_grid(grid);
    grid.rot90();
    cout << "Rotating..." << endl;
    check_grid(grid);
    grid.rot90();
    cout << "Rotating..." << endl;
    check_grid(grid);
    grid.flip();
    cout << "Flipping..." << endl;
    check_grid(grid);
    grid.rot90();
    cout << "Rotating..." << endl;
    check_grid(grid);
    grid.rot90();
    cout << "Rotating..." << endl;
    check_grid(grid);
    grid.rot90();
    cout << "Rotating..." << endl;
    check_grid(grid);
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
