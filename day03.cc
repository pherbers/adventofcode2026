#include "aoc.h"

#define DAY 3

using namespace std;

void run_day(std::ifstream *infile) {
    Grid<char> g(infile);
    cout << g.repr();

    int sqcount = 0;
    int rsqcount = 0;
    for(int y = 0; y < g.sizeY; y++) {
        for(int x = 0; x < g.sizeX; x++) {
            if(g.get(x,y) == '#') {
                // search to the right
                for(int u = 1; u < g.sizeX - x; u++) {
                    bool isSquare =
                        g.get(x + u, y) == '#' &&
                        g.get(x, y + u) == '#' &&
                        g.get(x + u, y + u) == '#';
                    sqcount += isSquare ? 1 : 0;

                    for(int v = 1; v < g.sizeY - y; v++) {

                        bool isRSquare =
                            g.get(x + u, y + v) == '#' &&
                            g.get(x - v, y + u) == '#' &&
                            g.get(x + u - v, y + u + v) == '#';
                        rsqcount += isRSquare ? 1 : 0;
                    }
                }
            }
        }
    }
    cout << "This grid has " << sqcount << " squares. QED." << endl;
    cout << "This grid has " << rsqcount + sqcount << " rotated squares. QED." << endl;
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
