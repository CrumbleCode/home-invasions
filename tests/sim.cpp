// Plays the rules without the game: what does a home pay, how does it differ, do the people behave.
#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>
#include "../src/rules.h"
using namespace rules;
static int bad = 0;
#define CHECK(x) do { if (!(x)) { printf("FAILED line %d: %s\n", __LINE__, #x); ++bad; } } while (0)
int main(int argc, char**) {
    if (argc > 1) {                                                         // sim.exe list: every home, its mood and its people
        const char* m[] = {"timid", "runners", "watchful", "defenders", "hotheads", "mixed"}; const char* c[] = {"flees", "hides", "gives up", "fights", "armed", "shouts"};
        for (const Home& h : kHomes) { printf("%s kind %d %s%s%s:", h.name, int(h.kind), m[int(moodOf(h))], facts(h).alarm ? facts(h).silent ? " SILENT ALARM" : " ALARM" : "", facts(h).pickOnly ? " SNAP" : ""); if (chestOf(h) != Chest::None) printf(chestOf(h) == Chest::Safe ? " SAFE" : " BOX"); if (const Dog* g = dogOf(h)) printf(" DOG-%s-%d", g->breed, int(g->is)); for (int p = 0; p < 3; ++p) { const Person w = personOf(h, p); printf(" %s%s %.2f", c[int(w.is)], w.calls ? "+calls" : "", w.nerve); } printf("\n"); }
        return 0;
    }
    const char* names[] = {"plain", "rich", "shady", "remote"};
    double mean[4];
    Dice d{42};
    for (int k = 0; k < 4; ++k) {
        std::vector<int> got; std::map<std::string, int> what; int none = 0; const int N = 20000;
        for (int i = 0; i < N; ++i) {
            const std::vector<int> things = stock(Kind(k), d);
            for (int t : things) what[kItem[t].name]++;
            const int w = worthOf(things); CHECK(w > 0 && w <= of(Kind(k)).most); got.push_back(w); none += things.size();
        }
        std::sort(got.begin(), got.end()); double sum = 0; for (int g : got) sum += g; mean[k] = sum / N;
        printf("%-7s mean $%4.0f  10%% $%4d  half $%4d  90%% $%4d  things %.1f |", names[k], mean[k], got[N / 10], got[N / 2], got[N * 9 / 10], double(none) / N);
        std::vector<std::pair<int, std::string>> w; for (auto& [a, b] : what) w.push_back({b, a}); std::sort(w.rbegin(), w.rend());
        for (size_t i = 0; i < 6 && i < w.size(); ++i) printf(" %s %.2f", w[i].second.c_str(), double(w[i].first) / N);
        printf("\n");
    }
    CHECK(mean[1] > 2 * mean[0]); CHECK(mean[2] > mean[0]); CHECK(mean[3] <= mean[0] * 1.15);
    double open = 0, pick = 0; int no = 0, np = 0, alarms[4]{}, count[4]{}, ch[6]{}, moods[6]{}, quietHomes = 0, noAlarm = 0, sameHomes = 0, couples = 0, coupleCalls = 0, alarmFlee = 0, alarmPeople = 0;
    for (const Home& h : kHomes) {
        const Facts f = facts(h), g = facts(h); CHECK(f.alarm == g.alarm && f.pickOnly == g.pickOnly);
        ++count[int(h.kind)]; alarms[int(h.kind)] += f.alarm; (f.pickOnly ? pick : open) += mean[int(h.kind)]; ++(f.pickOnly ? np : no);
        int callers = 0; bool same = true;
        for (int p = 0; p < 3; ++p) {
            const Person w = personOf(h, p); CHECK(w.is == personOf(h, p).is); ++ch[int(w.is)]; callers += w.calls; same = same && w.is == personOf(h, 0).is;
            if (f.alarm) ++alarmPeople, alarmFlee += w.is == Character::Flees;
            CHECK(!(w.calls && (f.alarm || w.is == Character::Fights || w.is == Character::Armed || w.is == Character::Blusters || w.is == Character::GivesUp)));
        }
        CHECK(callers <= 1); ++moods[int(moodOf(h))]; quietHomes += !callers && !f.alarm; noAlarm += !f.alarm; sameHomes += same;
    }
    printf("to break open: %d homes, mean $%.0f; snap gun only: %d homes, mean $%.0f\n", no, open / no, np, pick / np);
    CHECK(pick / np > 1.8 * open / no);
    printf("alarms: plain %d/%d rich %d/%d shady %d/%d remote %d/%d; people: flee %d hide %d give up %d fight %d armed %d shout %d\n", alarms[0], count[0], alarms[1], count[1], alarms[2], count[2], alarms[3], count[3], ch[0], ch[1], ch[2], ch[3], ch[4], ch[5]);
    printf("homes: timid %d runners %d watchful %d defenders %d hotheads %d mixed %d; without an alarm nobody calls in %d of %d, all three alike in %d; with an alarm %d of %d people run\n", moods[0], moods[1], moods[2], moods[3], moods[4], moods[5], quietHomes, noAlarm, sameHomes, alarmFlee, alarmPeople);
    CHECK(quietHomes > noAlarm * 55 / 100 && quietHomes < noAlarm * 80 / 100 && sameHomes < (no + np) / 5);
    // Sneaking past somebody asleep: never known. In sight and near: known within half a second. A broken door wakes who is near, not who is far.
    float a = 0; for (int i = 0; i < 1000; ++i) a = notice(a, {false, false, true, true}, .1f); CHECK(a == 0);
    a = 0; float t = 0; while (a < 1 && t < 9) a = notice(a, {true, false, false, true}, .05f), t += .05f; CHECK(t < .6f);
    a = 0; for (int i = 0; i < 20; ++i) a = notice(a, {true, false, true, true}, .1f); CHECK(a == 0);          // eyes shut
    CHECK(wake(Noise::DoorBroken, 3) >= kUneasy && wake(Noise::DoorBroken, 30) == 0);
    // A broken door: somebody awake near by is there before somebody asleep; who is far away never comes; nobody comes at once.
    CHECK(findsOut(Noise::DoorBroken, 3, false, .5f) < findsOut(Noise::DoorBroken, 3, true, .5f) && findsOut(Noise::DoorBroken, 25, false, 0) == 0 && findsOut(Noise::DoorBroken, 20, false, 1) > 0 && findsOut(Noise::DoorBroken, 20, false, 1) < 1 && findsOut(Noise::DoorBroken, 20, true, 1) < 4 && findsOut(Noise::Bark, 0, false, 0) >= 3);
    Alarm al; al.there = true; CHECK(!al.tick(99)); al.opened(); int told = 0; for (int i = 0; i < 1000; ++i) { told += al.tick(.1f); if (i == 50) CHECK(!al.loud()); if (i == 200) CHECK(al.loud()); } CHECK(told == 1);
    Alarm none; none.opened(); CHECK(!none.tick(1000));
    // Nobody home: over a hundred days, how many homes are empty at each hour? Never all, and at night hardly any. And every home is in at some time.
    const char* parts[] = {"noon", "evening (20)", "night (3)"}; const int hours[] = {12, 20, 3}; float share[3][4]{}; int never = 0, always = 0, all = 0, longest = 0;
    for (const Home& h : kHomes) {
        const Rhythm r = rhythmOf(h); int away = 0, run = 0; ++all;
        for (int day = 0; day < 100; ++day) for (int hour = 0; hour < 24; ++hour) {
            const bool a_ = nobodyIn(r, day, hour); away += a_; run = a_ ? run + 1 : 0; longest = std::max(longest, run);
            for (int p = 0; p < 3; ++p) if (hour == hours[p]) share[p][int(h.kind)] += a_ ? 1.f : 0.f;
        }
        never += !away; always += away > 100 * 24 * 7 / 10;
    }
    for (int p = 0; p < 3; ++p) { printf("nobody in, %-13s", parts[p]); for (int k = 0; k < 4; ++k) printf(" %s %2.0f%%", names[k], share[p][k] / float(count[k])); printf("\n"); }
    printf("longest away %d hours; never away %d of %d homes, mostly away %d\n", longest, never, all, always);
    CHECK(always == 0 && longest <= 24 * 4);
    CHECK(share[2][0] / float(count[0]) < 8 && share[0][0] / float(count[0]) > 25 && share[0][0] / float(count[0]) < 55);
    // Dogs: in every home that has a bed or bowl for one, always the same dog; some guard, most do not. Alarms: silent ones are the smaller part.
    int dogs = 0, temper[4]{}, silent = 0, withAlarm = 0;
    for (const Home& h : kHomes) {
        const Dog* g = dogOf(h); CHECK(g == dogOf(h) && (g || !dogPlace(h))); if (g) ++dogs, ++temper[int(g->is)];
        const Facts f = facts(h); withAlarm += f.alarm; silent += f.silent; CHECK(f.alarm || !f.silent);
    }
    printf("dogs in %d homes: guard %d, bark %d, shy %d, kind %d; alarms %d, of them silent %d\n", dogs, temper[0], temper[1], temper[2], temper[3], withAlarm, silent);
    CHECK(dogs > all / 6 && dogs < all / 3 && temper[0] > 5 && temper[0] < dogs * 6 / 10 && temper[1] && temper[2] && temper[3] && silent > 3 && silent < withAlarm / 2);
    // The squats: always somebody in, everybody comes at you, nobody phones, no alarm; there are drugs, and less of worth than in a shady home.
    for (const Home& h : kSquats) {
        const Rhythm r = rhythmOf(h); for (int day = 0; day < 100; ++day) for (int hour = 0; hour < 24; ++hour) CHECK(!nobodyIn(r, day, hour));
        CHECK(!facts(h).alarm && !facts(h).pickOnly); printf("%s:", h.name);
        for (int p = 0; p < 3; ++p) { const Person w = personOf(h, p); CHECK(!w.calls && w.nerve >= kBrave && (w.is == Character::Fights || w.is == Character::Armed || w.is == Character::Blusters)); printf(" %s %.2f", w.is == Character::Fights ? "fights" : w.is == Character::Armed ? "armed" : "shouts", w.nerve); }
        printf("\n");
    }
    CHECK(strangerFor(Kind::Squat) > kAsks && strangerFor(Kind::Plain) == kStranger);
    { int n[3] = {}, wrong = 0; for (const Home& h : kHomes) { const Chest c = chestOf(h); ++n[int(c)]; wrong += (c == Chest::Safe && h.kind != Kind::Rich && h.kind != Kind::Shady) || (c != Chest::None && h.kind == Kind::Squat); }
      double w = 0; for (int i = 0; i < 20000; ++i) for (int x : inSafe(i % 2 ? Kind::Rich : Kind::Shady, d)) w += kItem[x].worth / 20000.;
      printf("strongboxes %d, safes %d (about $%.0f)\n", n[1], n[2], w); if (wrong || n[1] < 10 || n[2] < 5 || w > 900) printf("FAILED: safes\n"), exit(1); }
    int drugs = 0, things = 0; double worth = 0; for (int i = 0; i < 20000; ++i) { bool has = false; for (int t : stock(Kind::Squat, d)) has = has || (t >= Weed && t <= Coke) || t >= Acid, worth += kItem[t].worth, ++things; drugs += has; }
    printf("squats: drugs in %.0f%%, mean $%.0f, things %.1f\n", drugs / 200., worth / 20000., things / 20000.);
    CHECK(drugs > 20000 * 85 / 100 && worth / 20000. < mean[2]);
    { bool seen[10] = {}; seen[1] = true;                                    // the keypad: every key can be reached, and no step leaves it
      for (int n = 0; n < 9; ++n) for (int k = 0; k < 10; ++k) if (seen[k]) for (int s = 0; s < 4; ++s) { const int to = keyNext(k, s == 0 ? 1 : s == 1 ? -1 : 0, s == 2 ? 1 : s == 3 ? -1 : 0); CHECK(to >= 0 && to <= 9); seen[to] = true; }
      for (const bool s : seen) CHECK(s);
      CHECK(keyNext(1, 1, 0) == 2 && keyNext(5, 0, 1) == 8 && keyNext(8, 0, 1) == 0 && keyNext(0, 0, -1) == 8); }
    printf(bad ? "%d FAILED\n" : "all good\n", bad); return bad != 0;
}
