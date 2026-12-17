# CCPROG2 MP: Basketball League Simulator

A C console program that runs a basketball league: it keeps league data, simulates games, prints box scores, records game history and supports save and load. It uses ANSI color codes for the console display.

By James Ron G. Bobadilla and John Lenard M. Culili.

## Files

| Folder | What it holds |
| --- | --- |
| `Good/` | Final version: `Bobadilla_Culili_MP.c` and its data files (`leaguedata.txt`, `boxscore.txt`, `history.txt`, `savegame.txt`) |
| `Legit/` | Earlier version (`maw.c`) with its own data files |

## Build and run

```powershell
cd Good
gcc -std=c99 -o league.exe Bobadilla_Culili_MP.c
.\league.exe
```

Run it from inside the folder so that it finds its `.txt` data files.
