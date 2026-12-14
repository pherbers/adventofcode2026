#include "aoc.h"
#include <cmath>
#include <cstdio>
#include <map>
#include <queue>
#include <regex>
#include <sstream>
#include <string>
#include <vector>

#define DAY 10

using namespace std;

static const int CONNR = 0x00001;
static const int CONNL = 0x00010;
static const int CONNU = 0x00100;
static const int CONND = 0x01000;
static const int BLOCKR = 0x10000;
static const int BLOCKL = 0x100000;
static const int BLOCKU = 0x1000000;
static const int BLOCKD = 0x10000000;


void run_day(std::ifstream *infile) {
    std::vector<pair<int, Grid<char>*>> subgrids = std::vector<pair<int, Grid<char>*>>();
    int region = 1;

    while(infile->peek() != EOF) {
        Grid<char>* g = new Grid<char>(infile);
        g->oob = '#';


        int last_x = -1;
        // find the individual subgrids
        for(int x = 0; x < g->sizeX; x++) {
            bool is_wall = true;
            for(int y = 0; y < g->sizeY; y++) {
                if(g->get(x, y) != '#') {
                    is_wall = false;
                }
            }
            if(is_wall and last_x >= 0) {
                auto subgrid = new Grid(*g, last_x, 0, x - last_x + 1, g->sizeY);
                subgrids.push_back(pair(region, subgrid));
            }
            if(is_wall) {
                last_x = x;
            }
        }

        region++;
        delete g;
    }

    long score = 1;
    int regionscore = 0;
    int prev_region = 1;

    for(auto [region, subgrid]: subgrids) {

        auto start = subgrid->find('@');
        auto end = subgrid->find('S');

        std::vector<Vector2i> out_path = std::vector<Vector2i>();
        subgrid->find_path(end, start, out_path);
        for(auto s: out_path) {
            subgrid->set(s.x, s.y, '*');
        }
        subgrid->set(start.x, start.y, '@');
        subgrid->set(end.x, end.y, 'S');

        cout << subgrid->repr() << endl;
        int instruction_count = out_path.size() - 1;
        cout << "Region " << region << " Shelter reached in " << instruction_count << " steps" << endl << endl << "- - -" << endl << endl;

        if(prev_region != region) {
            prev_region = region;
            score *= regionscore;
            regionscore = 0;
        }
        regionscore += instruction_count;
    }
    score *= regionscore;

    cout << endl << "Overall score: " << score << endl;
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
    cout << "Done." << endl;
    return 0;
}
