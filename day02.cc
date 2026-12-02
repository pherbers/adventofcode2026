#include "aoc.h"

#define DAY 2

using namespace std;


string optimize_distance(string program) {
    char* optpro = new char[program.size()];
    for(int i = 0; i < program.size(); i++) {
        switch(program[i]) {
            case 'r':
                optpro[i] = '0'; break;
            case 'o':
                optpro[i] = '5'; break;
            case 'y':
                optpro[i] = '4'; break;
            case 'g':
                optpro[i] = '3'; break;
            case 'b':
                optpro[i] = '2'; break;
            case 'v':
                optpro[i] = '1'; break;
        }
    }
    auto s = string(optpro);
    sort(s.begin(), s.end());
    char* optpro2 = new char[program.size()];

    for(int i = 0; i < s.size(); i++) {
        switch(s[i]) {
            case '0':
                optpro2[i] = 'r'; break;
            case '5':
                optpro2[i] = 'o'; break;
            case '4':
                optpro2[i] = 'y'; break;
            case '3':
                optpro2[i] = 'g'; break;
            case '2':
                optpro2[i] = 'b'; break;
            case '1':
                optpro2[i] = 'v'; break;
        }
    }
    cout << "Optimized program: " << endl << optpro2 << endl;
    return string(optpro2);
}

void robot_distance(const string program) {
    int pc = 0;
    int robot = 0;
    const string world = "roygbv";
    const int worldsize = 6;
    while (pc < program.size()) {
        char instruction = program[pc];
        do {
            robot++;
        }
        while(world[robot % worldsize] != instruction);
        pc++;
    }
    cout << "Robot travelled " << robot << " units." << endl;
}

void run_day(std::ifstream *infile) {
    string line;
    while(getline(*infile, line))
    {
        cout << "Program: " << endl << line << endl;
        robot_distance(line);
        auto optline = optimize_distance(line);
        robot_distance(optline);
    }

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
