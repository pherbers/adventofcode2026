#include "aoc.h"
#include <cmath>
#include <map>
#include <queue>
#include <regex>
#include <sstream>
#include <string>
#include <vector>

#define DAY 8

using namespace std;

void run_day(std::ifstream *infile) {
    string line;

    getline(*infile, line);
    string pw = line.substr(line.find(":") + 2, line.size());

    getline(*infile, line);
    int pw_start = stoi(line.substr(line.find(":") + 2, line.size()));

    getline(*infile, line);
    int pw_len = stoi(line.substr(line.find(":") + 2, line.size()));

    cout << "Starting pw: " << pw << endl << "Looking for " << pw_start << "+" << pw_len << endl;

    string pwmap = string(pw);
    pwmap.resize(pw_start + pw_len);

    int curlen = pw.length();
    int walkback = 0;
    int sublen = 1;
    while(curlen < pw_start + pw_len) {
        pwmap[curlen] = pwmap[walkback];
        walkback--;
        curlen++;
        if(walkback < sublen - 1) {
            sublen++;
            walkback = sublen * 2 - 2;
            cout << pwmap.substr(0, curlen + 1) << endl;
        }
    }

    cout << pwmap.substr(0, curlen + 1) << endl;
    cout << "Password is " << pwmap.substr(pw_start - 1, pw_len) << endl;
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
