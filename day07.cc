#include "aoc.h"
#include <map>
#include <regex>
#include <string>
#include <variant>

#define DAY 7

using namespace std;

class GeoSolver {
public:
    map<string, Vector2i> value_map = map<string, Vector2i>();
    map<string, string> rules = map<string, string>();

    regex re_position = regex("at (\\d+),(\\d+)");
    regex re_relative = regex("([+-]\\d+),([+-]\\d+) from ([A-Z]+)");
    regex re_center = regex("between ([A-Z]+) and ([A-Z]+)");


    void add_rule(string variable, string rule) {
        rules[variable] = rule;
    }

    void solve(string target) {
        cout << "Solving for " << target << endl;
        while(not value_map.contains(target)) {
            int i = 0;
            for(auto &[key, value] : rules) {
                if(value_map.contains(key))
                    continue;
                bool solved = solve_rule(key, value);
                if(solved)
                    i++;
            }
            cout << "Solved " << i << " rules this iteration" << endl;
            if(i == 0) {
                cout << "Nothing more to solve..." << endl;
                break;
            }
        }
        if(value_map.contains(target)) {
            auto shovelpos = value_map[target];
            cout << target << " is at " << shovelpos.x << "," <<  shovelpos.y << endl;
        } else {
            cout << "Could not find " << target << endl;
        }
    }

    bool solve_rule(string variable, string rule)  {
        smatch match;
        if(regex_match(rule, match, re_position)) {
            int x = stoi(match[1]);
            int y = stoi(match[2]);
            auto v = Vector2i(x, y);
            value_map[variable] = v;
            return true;
        } else if(regex_match(rule, match, re_relative)) {
            string dependant = match[3];
            if(!value_map.contains(dependant)) {
                return false;
            }
            Vector2i relative_to = value_map[dependant];
            int x = stoi(match[1]);
            int y = stoi(match[2]);
            auto v = Vector2i(x, y) + relative_to;
            value_map[variable] = v;
            return true;
        } else if(regex_match(rule, match, re_center)) {
            string dependant1 = match[1];
            string dependant2 = match[2];
            if(!(value_map.contains(dependant1) and value_map.contains(dependant2))) {
                return false;
            }
            Vector2i p1 = value_map[dependant1];
            Vector2i p2 = value_map[dependant2];
            auto v = (p1 + p2) / 2;
            value_map[variable] = v;
            return true;
        }

        return false;
    }
};

void run_day(std::ifstream *infile) {
    GeoSolver g = GeoSolver();


    string line;
    while(getline(*infile, line))
    {
        auto is = line.find(" is ");
        if(is != std::variant_npos) {
            auto var = line.substr(0, is);
            auto rule = line.substr(is + 4, line.length() - is - 4);
            cout << var << " is " << rule << endl;
            g.add_rule(var, rule);
        }

    }
    g.solve("SHOVEL");
    g.solve("X");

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
