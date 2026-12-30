// ways.exe FOLDER: every home in VI Interiors' folder of people: can everybody get out, hide, and reach everybody?
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include "../src/homes.h"
#include "../src/places.h"
#include "../src/ways.h"
int main(int c, char** v) {
    int homes = 0, none = 0, noOut = 0, noTo = 0, noHide = 0, tries = 0, steps = 0; float longest = 0, far_ = 0;
    for (const Home& h : kHomes) {
        std::ifstream f(std::filesystem::path(v[1]) / (std::string(h.name) + ".people.json"));
        if (!f) { ++none; continue; }
        const std::string text(std::istreambuf_iterator<char>(f), {}); const ways::Net n = ways::read(text); ++homes;
        const std::string as = std::string(h.name) + (text.find("\"exits\"") != std::string::npos ? c > 2 ? v[2] : "/17" : "");   // as the mod chooses
        if (n.empty()) { printf("%s: cannot be read\n", h.name); ++none; continue; }
        std::vector<ways::At> doors;
        for (const Door& d : kDoors) if (as == d.name) doors.push_back({d.x, d.y, d.z + 1.f});
        int bad = 0, badTo = 0;
        for (size_t i = 0; i < n.at.size(); i += 7) {
            const ways::At me = n.at[(i * 31 + 5) % n.at.size()]; ++tries;
            const auto w = ways::out(n, n.at[i], &me, doors); steps += int(w.size());
            float len = 0; for (size_t k = 1; k < w.size(); ++k) len = std::max(len, ways::flat(w[k - 1], w[k]));
            longest = std::max(longest, len);
            if (w.empty()) ++bad; else if (w.size() > 1) far_ = std::max(far_, ways::flat(w[w.size() - 2], w.back()));
            noHide += ways::hide(n, n.at[i], me).empty(); badTo += ways::to(n, n.at[i], me).empty();
        }
        noOut += bad; noTo += badTo;
        if (bad || badTo) printf("%s: %d without a way out, %d without a way to the player (doors %zu, places %zu)\n", h.name, bad, badTo, doors.size(), n.at.size());
    }
    printf("%d homes read, %d not; %d tries, %.1f steps on average; no way out %d, to the player %d, to hide %d; longest leg %.1f m, last step %.1f m\n", homes, none, tries, double(steps) / tries, noOut, noTo, noHide, longest, far_);
}
