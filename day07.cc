#include "aoc.h"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_keycode.h>
#include <SDL3/SDL_mouse.h>
#include <SDL3/SDL_oldnames.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_video.h>
#include <cstdint>
#include <map>
#include <regex>
#include <sstream>
#include <string>
#include <utility>
#include <variant>
#include <vector>

#define DAY 7

using namespace std;

//SDL init
#include <SDL3/SDL_init.h>
#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_ttf/SDL_ttf.h>

static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;
static Uint64 last_time = 0;

#define WINDOW_WIDTH 1280
#define WINDOW_HEIGHT 720

class GeoSolver {
public:
    map<string, Vector2i> value_map = map<string, Vector2i>();
    map<string, string> rules = map<string, string>();
    vector<pair<string, string>> edges = vector<pair<string, string>>();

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
            edges.push_back(pair<string, string>(variable, dependant));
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
            edges.push_back(pair<string, string>(variable, dependant1));
            edges.push_back(pair<string, string>(variable, dependant2));

            return true;
        }

        return false;
    }
};

GeoSolver g;
SDL_FPoint* points;
SDL_FPoint* render_points;
vector<pair<SDL_FPoint,SDL_FPoint>> render_lines;
int n_points;
string* point_names;
int min_x = INT32_MAX, min_y = INT32_MAX;
SDL_FPoint render_offset;
int mouse_x, mouse_y;
int point_index = 0;
float scale = 1.0;
string current_message;
bool dirty = true;

void run_day(std::ifstream *infile) {
    g = GeoSolver();

    vector<string> variables = vector<string>();

    string line;
    while(getline(*infile, line))
    {
        auto is = line.find(" is ");
        if(is != std::variant_npos) {
            auto var = line.substr(0, is);
            variables.push_back(var);
            auto rule = line.substr(is + 4, line.length() - is - 4);
            cout << var << " is " << rule << endl;
            g.add_rule(var, rule);
        }

    }
    g.solve("SHOVEL");
    for(auto v : variables) {
        g.solve(v);
    }

    n_points = g.value_map.size();
    points = new SDL_FPoint[n_points];
    render_points = new SDL_FPoint[n_points];
    point_names = new string[n_points];
    int i = 0;

    for(auto &[key, value]: g.value_map) {
        points[i] = SDL_FPoint(value.x, value.y);
        render_points[i] = SDL_FPoint(value.x, value.y);
        point_names[i] = key;
        i++;
        if(value.x < min_x)
            min_x = value.x;
        if(value.y < min_y)
            min_y = value.y;
    }
    render_offset.x = min_x;
    render_offset.y = min_y;

    render_lines = vector<pair<SDL_FPoint,SDL_FPoint>>();
    for(auto e : g.edges) {
        auto p1 = g.value_map[e.first];
        auto p2 = g.value_map[e.second];

        render_lines.push_back(pair(SDL_FPoint(p1.x, p1.y), SDL_FPoint(p2.x, p2.y)));
    }
}


SDL_AppResult SDL_AppInit(void **appstate, int argc, char **argv) {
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
        return SDL_APP_FAILURE;
    }

    run_day(&infile);

    infile.close();


    SDL_SetAppMetadata("Schatzsuche", "1.0", "de.prkmd.renderer-points");

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer("Schatzsuche", WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    SDL_SetRenderLogicalPresentation(renderer, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_LOGICAL_PRESENTATION_LETTERBOX);

    SDL_HideCursor();

    last_time = SDL_GetTicks();

    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

SDL_FPoint world_to_screen(SDL_FPoint world) {
    return SDL_FPoint((world.x - render_offset.x) / scale, (world.y - render_offset.y) / scale);
}
SDL_FPoint screen_to_world(SDL_FPoint screen) {
    return SDL_FPoint((screen.x * scale + render_offset.x), (screen.y * scale + render_offset.y));
}

/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void *appstate)
{
    if(!dirty)
        return SDL_APP_CONTINUE;
    SDL_Rect viewport;
    const Uint64 now = SDL_GetTicks();
    const float elapsed = ((float) (now - last_time)) / 1000.0f;  /* seconds since last iteration */

    last_time = now;

    for(int i = 0; i < n_points; i++) {
        auto w = world_to_screen(points[i]);
        render_points[i].x = w.x;
        render_points[i].y = w.y;
    }

    /* as you can see from this, rendering draws over whatever was drawn before it. */
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);  /* black, full alpha */
    SDL_RenderClear(renderer);  /* start with a blank canvas. */
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);  /* white, full alpha */
    SDL_RenderPoints(renderer, render_points, n_points);  /* draw all the points! */
    for(auto e : render_lines) {
        auto p1 = world_to_screen(e.first);
        auto p2 = world_to_screen(e.second);
        SDL_RenderLine(renderer, p1.x, p1.y, p2.x, p2.y);
    }
    auto screen_center = screen_to_world(SDL_FPoint(WINDOW_WIDTH/2, WINDOW_HEIGHT/2));
    SDL_RenderDebugTextFormat(renderer, 8.f, 8.f, "Position: %"  SDL_PRIs32 ",%" SDL_PRIs32 "\nScale: %f", (int)screen_center.x, (int)screen_center.y, scale);
    auto mouse_world = screen_to_world(SDL_FPoint(mouse_x, mouse_y));
    SDL_RenderDebugTextFormat(renderer, mouse_x + 8, mouse_y + 8, "%"  SDL_PRIs32 ",%" SDL_PRIs32, (int)mouse_world.x, (int)mouse_world.y);

    SDL_RenderLine(renderer, mouse_x - 16, mouse_y, mouse_x - 8, mouse_y);
    SDL_RenderLine(renderer, mouse_x + 16, mouse_y, mouse_x + 8, mouse_y);
    SDL_RenderLine(renderer, mouse_x, mouse_y - 16, mouse_x, mouse_y - 8);
    SDL_RenderLine(renderer, mouse_x, mouse_y + 16, mouse_x, mouse_y + 8);

    /* You can also draw single points with SDL_RenderPoint(), but it's
       cheaper (sometimes significantly so) to do them all at once. */

    SDL_RenderPresent(renderer);  /* put it all on the screen! */

    dirty = false;

    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

void go_to_point(int index) {
    int i = index % n_points;
    if(i < 0)
        i += n_points;
    string pointname = point_names[i];
    auto vec = g.value_map.at(pointname);
    cout << "Showing point " << pointname << " (" << i << "/" << n_points << ") [" << vec.x << "," << vec.y << "]" <<  endl;
    int ww, wh;
    SDL_GetWindowSize(window, &ww, &wh);
    render_offset.x = vec.x - WINDOW_WIDTH/2 * scale;
    render_offset.y = vec.y - WINDOW_HEIGHT/2  * scale;

}

void set_zoom(float zoom) {
    scale = max(1.0f, zoom);
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
    if (event->type == SDL_EVENT_QUIT) {
        dirty = true;
        return SDL_APP_SUCCESS;  /* end the program, reporting success to the OS. */
    }
    if(event->type == SDL_EVENT_KEY_DOWN) {
        dirty = true;
        switch(event->key.key) {
            case SDLK_RIGHT:
                render_offset.x += 100; break;
            case SDLK_LEFT:
                render_offset.x -= 100; break;
            case SDLK_UP:
                render_offset.y -= 100; break;
            case SDLK_DOWN:
                render_offset.y += 100; break;
            case SDLK_PERIOD:
                go_to_point(++point_index); break;
            case SDLK_COMMA:
                go_to_point(--point_index); break;
            case SDLK_MINUS:
                set_zoom(scale + 1.0f); break;
            case SDLK_PLUS:
                set_zoom(scale - 1.0f); break;
        }
        return SDL_APP_CONTINUE;
    }
    if(event->type == SDL_EVENT_MOUSE_MOTION) {
        dirty = true;
        mouse_x = event->motion.x;
        mouse_y = event->motion.y;
        return SDL_APP_CONTINUE;
    }
    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

void SDL_AppQuit(void *appstate, SDL_AppResult result) {
    cout << "Shutting down..." << endl;
}
