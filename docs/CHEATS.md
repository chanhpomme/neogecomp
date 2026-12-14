# Your own cheats

A game reads the cheat files other emulators have for it, and lists their cheats on the in-game menu's **Cheats** tab.
Each is off until you switch it on, and can be switched any time while you play.

Put the file in the `cheats` folder beside the launcher's settings, named after the game's ROM set (the README's table
has them):

| File | What it is |
| --- | --- |
| `cheats/kof98.ini` | FinalBurn Neo's, from [its cheats](https://github.com/finalburnneo/FBNeo-cheats): the whole folder can be copied in |
| `cheats/kof98.xml` | MAME's: the file of that name inside `cheat.7z` ([Pugsy's Cheats](https://www.mamecheat.co.uk/)), taken out of it |
| `cheats/kof98.dat` | Nebula's and Kawaks', which FinalBurn Neo reads too |

| | The folder |
| --- | --- |
| macOS | `~/Library/Application Support/Neogecomp/cheats/` |
| Linux, Steam Deck | `~/.local/share/Neogecomp/cheats/` |
| Windows | `%APPDATA%\Neogecomp\cheats\` |
| Portable mode | `user/Neogecomp/cheats/` beside the launcher |

A game makes the folder the first time it starts. It reads its files as it starts, so start it again after adding one. A
game may have all three files. A `cheats` folder in the game's own settings folder is read before the shared one.

None are included: the files are other people's work, kept up by them.

## What works

Nearly everything that changes the game's memory: values held, values set once, choices of several (a stage, a
character), and MAME's conditions and sums. Of the files there were for the first 25 games in December 2026, 690 of FinalBurn
Neo's 692 cheats are read and 630 of MAME's 723.

The rest are left out, and the game's log says which and why. They are those that:

- **change the program** ("Hit Anywhere", "Enable Omega Rugal"): the games here are translated ahead of time and not
  run from the ROM, so a change to the ROM would do nothing;
- **change the sound processor's memory**, such as MAME's music choosers.

Also not read: MAME's old single `cheat.dat` (from before 2008), and `include` lines in FinalBurn Neo's files.

A cheat that does its work once, as you switch it on, is off again the next time the game starts; the others stay as you
left them. A cheat can still upset a game that was never meant to have that value there: switch it off, or reset.

Online, and in a Score attack, they are all off. A match replay made with cheats on needs the same files to play back.

## Writing one

FinalBurn Neo's form is the simplest. Addresses are the 68000's, in its work RAM (`100000` to `10FFFF`), and each
write is a byte:

```
cheat "Infinite Time"
default 0
0 "Off"
1 "On", 0, 0x10A83A, 0x60
```

The numbers after a choice's name are the processor (always 0), the address and the value, and as many more threes as
it needs. For a condition, or a word at a time, write MAME's form instead.
