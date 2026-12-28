# MyGKrellm

A system monitor for Linux in C++20. It shows the machine, the processor, the memory, the battery and the network, in the terminal (ncurses) or in a window (SFML), and goes from one to the other without stopping.

![The MyGKrellm window: system, memory, processor, battery and network panels](docs/screenshot.png)

- **Team:** 3 students, one weekend
- **My part:** the module that reads the system (`src/module/`): processor, memory, battery and network figures from `/proc` and `/sys`, and the interface that both displays read. The two displays were written by my teammates.

## Build and run

Requirements: Linux, g++ with C++20, make, ncurses, SFML 2.5 or 2.6 (not SFML 3).

```sh
make
./MyGKrellm NCURSES    # in the terminal, at least 38 lines high
./MyGKrellm SFML       # in a window; start it from the root of the repository
```

In the terminal, `s` opens the window and `q` leaves. In the window, `N` goes back to the terminal and `Q` leaves.

## Corrected after the project

- It stopped at startup when `HOSTNAME` was not exported, and in the window on a computer without a battery.
- The network figures were wrong: the displays gave the path of the file instead of one of its lines.
- In the terminal, used and available memory were swapped.
- The font and the background picture were replaced by free ones.

## Known limits

- CPU activity is the average since the computer started.
- In the window, only the date, the memory bar and the battery bar are refreshed.

The font is DejaVu Sans; its license is next to it, in `src/graphical/SFML/asset/`.

---

School project at Epitech (France). More projects: [hedibannour.com](https://hedibannour.com/projects/)
