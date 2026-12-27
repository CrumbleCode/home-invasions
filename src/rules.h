// The rules of Home Invasions, without the game: what is in a home, who lives there, what they notice, when police come.
// tests/sim.cpp plays them by the thousand. What things are worth was read from the game.
#pragma once
#include <algorithm>
#include <cstdint>
#include <vector>
#include "homes.h"

namespace rules {

// The same home always has the same people, alarm and most it can hold; what lies in it is new every time.
struct Dice {
    uint64_t s;
    uint32_t next() { s += 0x9E3779B97F4A7C15ull; uint64_t z = s; z = (z ^ z >> 30) * 0xBF58476D1CE4E5B9ull; z = (z ^ z >> 27) * 0x94D049BB133111EBull; return uint32_t((z ^ z >> 31) >> 32); }
    float roll() { return float(next()) / 4294967296.f; }          // 0 up to 1
    bool chance(float p) { return roll() < p; }
    int between(int low, int high) { return low + int(roll() * float(high - low + 1)); }
};
inline uint64_t hashOf(const char* name) { uint64_t h = 1469598103934665603ull; for (; *name; ++name) h = (h ^ uint8_t(*name)) * 1099511628211ull; return h; }

// ---- Loot: things of the game itself that lie in the home. The player picks them up with the game's own action, and the game puts them in the
// bag it gives for that. worth: what the game's own counter said on 2026-12-26 (LMB); for cash the middle of what was seen.
// guess: not measured yet.
struct Item { const char* name; const char* model; int worth; bool guess; };
enum : int { CashClip, CashEnvelope, CashRoll, Jewels, Weed, Shrooms, Pills, Crystal, Ecstasy, Coke, kItems };
inline const Item kItem[kItems] = {
    {"cash clip", "prop_am_com_cash_clip_pocket_01a", 44, false}, {"cash envelope", "prop_am_com_cash_envelope_pocket_01a", 71, false},
    {"cash roll", "prop_am_com_cash_roll_pocket_01a", 88, false}, {"jewelry", "prop_am_com_gems_bagged_01a", 300, false},
    {"weed", "prop_am_com_drugs_weed_bagged_01a", 150, false}, {"shrooms", "prop_am_com_drugs_mushrooms_bagged_01a", 150, false},
    {"pills", "prop_am_com_drugs_pharma_bagged_01a", 260, false}, {"crystal", "prop_am_com_drugs_meth_bagged_01a", 280, false},
    {"ecstasy", "prop_am_com_drugs_ecstacy_bagged_01a", 330, false}, {"cocaine", "prop_am_com_drugs_coke_bagged_01a", 400, false}};
struct Odds { int item; int weight; };
struct KindRules {
    int low, high;            // how many things lie in a home
    int most;                 // what they are worth together at most
    float alarm, armed;       // how often there is an alarm, and how often a resident has a gun
    float pickOnly;           // how often the door can't be broken open: the snap gun only
    std::vector<Odds> odds;
};
inline const KindRules& of(Kind k) {
    static const KindRules t[] = {
        /* Plain  */ {1, 3, 450, .04f, .06f, .00f, {{CashClip, 40}, {CashEnvelope, 28}, {CashRoll, 14}, {Jewels, 14}, {Weed, 4}}},
        /* Rich   */ {3, 5, 1400, .65f, .08f, 1.00f, {{CashEnvelope, 16}, {CashRoll, 24}, {Jewels, 56}, {Coke, 4}}},
        /* Shady  */ {2, 5, 1100, .30f, .20f, .35f, {{CashClip, 12}, {CashEnvelope, 10}, {CashRoll, 34}, {Pills, 12}, {Ecstasy, 9}, {Coke, 9}, {Weed, 12}, {Jewels, 2}}},
        /* Remote */ {1, 3, 420, .00f, .28f, .00f, {{CashClip, 50}, {CashEnvelope, 20}, {Weed, 16}, {Shrooms, 6}, {Crystal, 6}, {Jewels, 2}}},
    };
    return t[int(k)];
}
constexpr float kMixed = .05f;   // now and then something of another kind of home
// What lies in a home this time.
inline std::vector<int> stock(Kind k, Dice& d) {
    const KindRules& home = of(k);
    std::vector<int> out;
    int worth = 0;
    for (int n = d.between(home.low, home.high); n > 0; --n) {
        const KindRules& from = d.chance(kMixed) ? of(Kind(d.between(0, 3))) : home;
        int all = 0;
        for (const Odds& o : from.odds) all += o.weight;
        int at = d.between(1, all), item = CashClip;
        for (const Odds& o : from.odds) if ((at -= o.weight) <= 0) { item = o.item; break; }
        if (worth + kItem[item].worth > home.most) item = CashClip;
        if (worth + kItem[item].worth > home.most) break;
        worth += kItem[item].worth;
        out.push_back(item);
    }
    return out;
}
inline int worthOf(const std::vector<int>& things) { int w = 0; for (int i : things) w += kItem[i].worth; return w; }

// ---- What a home is, always the same.
struct Facts { bool alarm, pickOnly; };
inline Facts facts(const Home& h) { Dice d{hashOf(h.name)}; const KindRules& r = of(h.kind); Facts f; f.alarm = d.chance(r.alarm); f.pickOnly = d.chance(r.pickOnly); return f; }

// ---- When nobody is home: every home its own rhythm, the same for everybody, so that watching a home pays. day counts on from any start.
struct Rhythm { bool work; int leaves, back, freeDay; int outOn; int outFrom, outTo; int tripEvery, tripAt, tripDays; };
inline Rhythm rhythmOf(const Home& h) {
    Dice d{hashOf(h.name) ^ 0xA24BAED4963EE407ull}; Rhythm r{};
    r.work = d.chance(h.kind == Kind::Plain ? .55f : h.kind == Kind::Rich ? .60f : .25f);   // everybody out by day: work, school
    r.leaves = d.between(7, 9); r.back = d.between(15, 18); r.freeDay = d.between(0, 6);        // two days a week they stay in
    r.outOn = d.between(0, 6); r.outFrom = d.between(18, 20); r.outTo = d.between(22, 23);      // one evening a week out
    r.tripEvery = d.between(12, 24); r.tripAt = d.between(0, r.tripEvery - 1); r.tripDays = d.chance(h.kind == Kind::Rich ? .6f : .2f) ? d.between(2, 3) : 0;
    return r;
}
inline bool nobodyIn(const Rhythm& r, int day, int hour) {
    const int week = day % 7;
    if ((day + r.tripAt) % r.tripEvery < r.tripDays) return true;                            // away for a few days
    if (r.work && week != r.freeDay && week != (r.freeDay + 1) % 7 && hour >= r.leaves && hour < r.back) return true;
    return week == r.outOn && hour >= r.outFrom && hour < r.outTo;
}

// ---- Residents: each their own character, always the same.
enum class Character { Flees, Hides, GivesUp, Fights, Armed };
inline Character characterOf(const Home& h, int person) {
    Dice d{hashOf(h.name) ^ (uint64_t(person + 1) * 0xD6E8FEB86659FD93ull)};
    const float armed = of(h.kind).armed, at = d.roll();
    if (at < armed) return Character::Armed;
    const float rest = (at - armed) / (1.f - armed);
    return rest < .34f ? Character::Flees : rest < .62f ? Character::Hides : rest < .84f ? Character::GivesUp : Character::Fights;
}
constexpr float kOnTheSpot = .45f;            // how often somebody the burglar does not see picks up the phone right there, and does not run first
constexpr bool calls(Character c) { return c == Character::Flees || c == Character::Hides; }

// What somebody has noticed: 0 nothing, from kUneasy on they go and look, at 1 they know.
constexpr float kUneasy = .35f;
struct Senses { bool sees, hears, asleep, close; };
inline float notice(float now, const Senses& s, float seconds) {
    float up = 0;
    if (s.sees && !s.asleep) up += s.close ? 2.5f : 1.0f;       // known in 0.4 s near by, in a second across the room
    if (s.hears) up += s.asleep ? .25f : .6f;
    return std::clamp(now + (up > 0 ? up : -.08f) * seconds, 0.f, 1.f);
}
enum class Noise { DoorBroken, Shot, AlarmLoud };
inline float wake(Noise n, float metres) {                      // how much of a loud noise reaches somebody, asleep or not
    const float reach = n == Noise::DoorBroken ? 18.f : n == Noise::Shot ? 60.f : 45.f;
    return metres >= reach ? 0.f : std::min(1.f, 1.3f * (1.f - metres / reach));
}

// A loud noise somebody took notice of: they go and look, and find the burglar out by themselves. Seconds until then; 0: they did not take notice.
inline float findsOut(Noise n, float metres, bool asleep, float roll) {
    const float w = wake(n, metres);
    return w < kUneasy ? 0.f : (asleep ? 9.f : 3.f) + 7.f * roll + 6.f * (1.f - w);
}

// ---- The call and the alarm.
constexpr float kDial = 20.f;                 // seconds with the phone before the police know; a threat or a blow stops it
constexpr float kPoliceAfterCall = 25.f;      // and before they are sent
struct Alarm {
    bool there = false, on = false, called = false;
    float t = 0;
    static constexpr float kSilent = 12.f, kCalls = 40.f;   // the box beeps; then it is loud; then the police know
    bool loud() const { return on && t >= kSilent; }
    void opened() { if (there) on = true; }
    bool tick(float seconds) {                // true once: the police know
        if (!on || called) return false;
        t += seconds;
        return called = t >= kCalls;
    }
};
}  // namespace rules
