#include "aoc.h"
#include <functional>
#include <ios>
#include <map>
#include <queue>
#include <regex>
#include <string>
#include <vector>

#define DAY 5

using namespace std;

class Microwave {
    public:
        vector<string> *buttons;
        const regex re_append   = regex("\\[(\\d)\\]");
        const regex re_mult     = regex("\\[\\*(\\d)\\]");
        const regex re_divide   = regex("\\[\\/(\\d)\\]");
        const regex re_replace  = regex("\\[(\\d)->(\\d)\\]");
        const regex re_oct      = regex("\\[oct\\]");
        const regex re_bksp     = regex("\\[bksp\\]");

        int display;

        Microwave() {
            buttons = new vector<string>();
            reset();
        }

        void reset() {
            display = 0;
        }

        void setDisplay(int d) {
            if(d > 9999)
                return;
            display = d;
        }

        void push_button(int index) {
            if(index < 0 || index >= buttons->size())
                return;
            auto button = buttons->at(index);
            smatch subs;

            // Append
            if(regex_match(button, subs, re_append)) {
                string disp = to_string(display);
                disp.append(subs[1]);
                setDisplay(stoi(disp));
            }

            // Mult
            else if(regex_match(button, subs, re_mult)) {
                int mult = stoi(subs[1]);
                setDisplay(display * mult);
            }

            // Divide
            else if(regex_match(button, subs, re_divide)) {
                int div = stoi(subs[1]);
                setDisplay(display / div);
            }

            // Replace
            else if(regex_match(button, subs, re_replace)) {
                string disp = to_string(display);
                for (int i = 0; i < disp.length(); i++) {
                    if(disp[i] == subs[1])
                        disp.replace(i, 1, subs[2]);
                }
                setDisplay(stoi(disp));
            }

            // Oct
            else if(regex_match(button, subs, re_oct)) {
                string disp = std::format("{:o}", display);
                setDisplay(stoi(disp));
            }

            // Backspace
            else if(regex_match(button, subs, re_bksp)) {
                string disp = to_string(display);
                disp = disp.substr(0, disp.length() - 1);
                if(disp.length() > 0)
                    setDisplay(stoi(disp));
                else
                    display = 0;
            }
        }

        void run_triple(int x, int y, int z) {
            reset();
            push_button(x);
            push_button(y);
            push_button(z);

        }
};

void analyze_microwave(Microwave *m) {
    auto closed = map<int, bool>();
    auto open = queue<int>();
    open.push(0);

    while(!open.empty()) {
        int val = open.front();
        closed[val] = true;
        open.pop();
        for (int iCmd = 1; iCmd < m->buttons->size(); iCmd++) {
            m->setDisplay(val);
            m->push_button(iCmd);
            int newVal = m->display;
            if(!closed.contains(newVal)) {
                open.push(newVal);
            }
        }
    }

    int sum = 0;
    for (auto const& [key, val] : closed) {
        sum += key;
    }
    cout << "----------" << endl;
    cout << "Total: " << sum << endl;

}

void run_day(std::ifstream *infile) {

    string line;
    Microwave m;

    m.buttons->push_back("[NOOP]");

    while(getline(*infile, line, ' '))
    {
        cout << line << endl;
        if(line.length() > 1)
            m.buttons->push_back(line);
    }

    auto reg = map<int, string>();

    // Push ALL the buttons!!!
    for (int x = 0; x < m.buttons->size(); x++) {

        for (int y = 0; y < m.buttons->size(); y++) {

            for (int z = 0; z < m.buttons->size(); z++) {
                string prog = m.buttons->at(x) + " " + m.buttons->at(y) + " " + m.buttons->at(z);
                m.run_triple(x, y, z);
                cout << prog << ": ";
                reg[m.display] = prog;
                cout << m.display << endl;
            }
        }
    }
    cout << "----------" << endl;
    int sum = 0;
    for (auto const& [key, val] : reg) {
        sum += key;
        cout << key << "\t" << val << endl;
    }
    cout << "----------" << endl;
    cout << "Total: " << sum << endl;

    analyze_microwave(&m);
    // m.reset();
    // cout << m.display << endl;
    // m.push_button(1);
    // cout << m.display << endl;
    // m.push_button(5);
    // cout << m.display << endl;
    // m.push_button(6);
    // cout << m.display << endl;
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
