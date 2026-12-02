#include "aoc.h"

#define DAY 1

using namespace std;

void run_day(std::ifstream *infile) {
    string line;
    auto map = std::map<int, int>();
    while(getline(*infile, line))
    {
        int number = stoi(line);
        if(!map.contains(number)) {
            map[number] = 0;
        }
        map[number] += 1;
    }

    std::vector<std::pair<int, int>> pairs;
    for (auto itr = map.begin(); itr != map.end(); ++itr)
        pairs.push_back(*itr);

    sort(pairs.begin(), pairs.end(), [=](std::pair<int, int>& a, std::pair<int, int>& b)
    {
        return a.second > b.second;
    }
    );
    cout << pairs[0].first << ":\t" << pairs[0].second << endl;
    cout << pairs[1].first << ":\t" << pairs[1].second << endl;
    cout << pairs[2].first << ":\t" << pairs[2].second << endl;

    int theID = pairs[0].first * pairs[1].first * pairs[2].first;

    cout << "ID: " <<  theID << endl;

    cout << endl << "Lowest IDs" << endl << "========" << endl;

    sort(pairs.begin(), pairs.end(), [=](std::pair<int, int>& a, std::pair<int, int>& b)
    {
        return a.second < b.second;
    }
    );
    cout << pairs[0].first << ":\t" << pairs[0].second << endl;
    cout << pairs[1].first << ":\t" << pairs[1].second << endl;
    cout << pairs[2].first << ":\t" << pairs[2].second << endl;

    int theID2 = pairs[0].first * pairs[1].first * pairs[2].first;

    cout << "ID: " <<  theID2 << endl;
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
