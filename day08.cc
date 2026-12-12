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
    const int pw_start = stoi(line.substr(line.find(":") + 2, line.size()));

    getline(*infile, line);
    const int pw_len = stoi(line.substr(line.find(":") + 2, line.size()));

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

    int l = pw.length();
    // for(int i = 0; i < 12; i++) {
    //     cout << i << ": " <<  i * (i + 1) / 2 + l << endl;
    // }

    stringstream longpw = stringstream();

    long extrastart = pw_start + 100000000000000;

    for(long epos = extrastart; epos < extrastart + pw_len; epos++) {
        long x = epos;
        // f(n) = n * (n + 1) / 2 + l
        // f(n) = 0.5n² + 0.5n + l
        // 0 = n² + n - 2x + l/2
        // pq-Formel:
        // positive n: -1/2 + sqrt(1/4 + 2x - l*2)
        //
        cout << x << "--";
        while(x > pw.length()) {
            double nf = -0.5 + sqrt(0.25 + 2. * (x - 1) - l*2.);
            long ni = floorl(nf);
            long nbase = ni * (ni + 1) / 2 + l;
            long offset = x - nbase;
            long ndownbase = (ni - 1) * ((ni - 1) + 1) / 2 + l;
            x = 2*ni + 2 - offset;
            cout << x << "--";
            if(x <= 0) {
                cout << "Kaputt" << endl;
                break;
            }
        }
        cout << pw[x - 1] << endl;
        longpw << pw[x-1];
    }

    cout << "Extra secure password: " << longpw.str() << endl;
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
