# Home Invasions

<p align="center"><img src="assets/cover.jpg" alt="Home Invasions: the logo above a dark figure before a house with lit windows, at night" width="100%"></p>

<p align="center">
  <a href="https://aviary.at/open/?mod=home-invasions"><img src="https://aviary.at/img/install-badge.svg" alt="Install with aVIary" height="36"></a>
</p>

Break into the homes of Leonida. A mod for GTA VI on PC, on top of VI Interiors, which gives the houses their insides.

> [!CAUTION]
> **Own your copy of the game.** This is a free, fan-made, single-player mod: play it offline, at your own risk, without warranty (see [LICENSE](LICENSE)).
> It contains no files of the game. GTA VI and its names are trademarks of Rockstar Games / Take-Two Interactive; this project is not affiliated with them.

## What it does
- **Getting in is the game's own.** Run at the door to break it open, loudly, or use the snap gun, quietly. The richest homes only give way to the snap gun.
- **What you find lies there for real:** on tables, dressers, bookshelves, beds and sofas. You pick it up with the game's own button and it goes in the game's own bag. Cash of all kinds and now and then a jewel in ordinary homes, many jewels in rich ones, more cash and drugs in shady ones, a little of that out in the country. It is the game's own loot, so what a fence pays for it is up to the game; pawn shops only take collectibles.
- **Every home is different, and so are its people.** Some are terrified and hide, some run, some shout at you and then come at you, some fight at once, a few are armed. A gun stops the timid ones, not the brave. They hear you, unless you sneak. They see you, unless you stay out of sight. At night most are asleep.
- **No stars until somebody calls,** and that does not happen in every home. You can hear them, and a call takes twenty seconds. Aim at the caller, or knock them down, and it stops.
- **Alarms**, most of all in rich and shady homes: first the box beeps, then the siren goes, then the police know. The box hangs by the door: get to it in time and switch it off. It takes two seconds, or a bit more with the siren on. Walk away and you let go at once.
- **Silent alarms** make no sound at all: only a light on the box tells you, and the police come without a warning.
- **Dogs** in about one home in four. Some guard the place and bite, some only bark and wake everybody, some hide from you, some just like company.
- **Safes** in some rich and shady homes, and small strongboxes in others. A safe can be forced, which takes ten seconds and is loud, or opened with the key or the code of whoever lives there. A code you type in yourself on the keypad, and the door swings open.
- **Some homes are open by day.** You can walk in, but the people there do not know you, and when you stay they treat you as a burglar.
- **Squats** (with VI Interiors 0.7.1-win.15 or newer): drugs on the mattresses and crates, and people with no patience for strangers. They come at you, they never call the police, and there is always somebody in.
- **Sometimes nobody is home.** Every home has its own rhythm, so it pays to watch one first (with VI Interiors 0.7.1-win.13 or newer).
- **Stand still at a door** for a moment to notice what you can: who is in, a dog, an alarm box, a door that will not give.
- A home you emptied stays empty for about a week in the game.

<p>
  <img src="docs/screenshots/door.jpg" alt="At a locked door: use the snap gun, or break it open" width="49%">
  <img src="docs/screenshots/loot.jpg" alt="Cash on a bedside table, with the loot bag on" width="49%">
  <img src="docs/screenshots/resident.jpg" alt="A resident with his hands up while somebody else calls the police" width="49%">
  <img src="docs/screenshots/alarm.jpg" alt="The alarm box on the wall by the door, with the button to switch it off" width="49%">
  <img src="docs/screenshots/safe.jpg" alt="A resident at the table, held at gunpoint, tells the code of the safe" width="49%">
  <img src="docs/screenshots/dog.jpg" alt="At a safe, while a guard dog looks on from the kitchen" width="49%">
</p>

## You need
The easiest way is the button at the top: [aVIary](https://aviary.at), a mod manager for GTA VI, puts what is needed in place too.

- VI Interiors 0.7.1-win.11 or newer; from 0.7.1-win.13 on there are also homes where nobody is in, and from 0.7.1-win.15 on there are squats. Most homes are in its addition "147 More Homes"; the mod uses the ones you have
- VISE

## Settings
`HomeInvasions.ini`, next to the mod:

| Setting | What it does | Standard |
|---|---|---|
| `messages` | the short lines on the screen | 1 |
| `alarms` | homes can have an alarm | 1 |
| `alarm_volume` | how loud, 0 to 100 | 50 |
| `police` | calls and alarms bring the police | 1 |
| `residents` | the people notice you | 1 |
| `nobody_home` | at times nobody is in | 1 |
| `dogs` | some homes have a dog | 1 |
| `safes` | some homes have a safe or a strongbox | 1 |
| `door_icons` | the doors that VI Interiors puts on the map stay there (needs a version of VI Interiors that can hide them) | 0 |
| `empty_for_minutes` | minutes of play before there is something again | 336 |

## Not in it yet
Jobs, mansions, and neighbours who call.

## Building it yourself
Visual Studio 2022 with C++, then `build.bat`. `tests/build_sim.bat` plays the rules thousands of times without the game.

## Credits
See [NOTICE.md](NOTICE.md). MIT, see [LICENSE](LICENSE).
