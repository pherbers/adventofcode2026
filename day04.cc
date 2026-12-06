#include "aoc.h"
#include <sstream>

#define DAY 4

using namespace std;

string anaylze_barcode_stride_offset(const string code, const int stride, const int offset) {
    stringstream ss;
    int parts = code.length() / stride + 1;
    for(int pos = 0; pos < stride; pos++) {
        char initer = '?';
        for(int p = 0; p <= parts; p++) {
            int ppos = p * stride + pos - offset;
            char partchar = (ppos < code.length() && ppos >= 0) ? code[ppos] : '?';
            if(initer == '?' && partchar != '?') {
                // Case: we don't know what the code at this point should be
                initer = partchar;
            } else if (partchar == '?') {
                // Case: we know what the code at this point should be, but it doesnt matter for this pos
                continue;
            } else if(initer != partchar) {
                // Case: we know what the code at this point should be, and it doesnt match (failure case)
                return "";
            } else {
                // Case: we know what the code at this point should be, and it matches
                continue;
            }
        }
        ss << initer;
    }
    return ss.str();
}

string anaylze_barcode_stride(const string code, const int stride) {
    int max_offset = code.length() % stride;
    for(int offset = 0; offset <= max_offset; offset++) {
        string analysis = anaylze_barcode_stride_offset(code, stride, offset);
        if(analysis.length() > 0)
            return analysis;
    }
    return "";
}

int analyze_barcode(const string code) {
    for(int i = 1; i < code.length(); i++) {
        if(i % 10 == 0)
            cout << i << "/" << code.length() << "\r" << std::flush;
        auto analysis = anaylze_barcode_stride(code, i);
        if(analysis.length() > 0) {
            cout << "Code: " << code << endl << "Matches with: " << analysis << "(" << i << ")" << endl;
            return i;
        }
    }
    cout << code << endl << "No cycle detected. (" << code.length() << ")" << endl;
    return code.length();
}

void run_day(std::ifstream *infile) {
    int total = 0;
    string line;
    stringstream bigcode_ss;
    while(getline(*infile, line))
    {
        total += analyze_barcode(line);
        bigcode_ss << line;
    }
    cout << "Total: " << total << endl;

    auto analysis = analyze_barcode(bigcode_ss.str());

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
