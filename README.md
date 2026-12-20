# Cinema App

Console cinema booking system (C++), with a Qt Widgets GUI in progress (`gui/`).

## Run the console program
- **Visual Studio:** File > Open > Folder, pick `cinema_console` as the startup item, F5.
- **g++:** `g++ -std=c++20 -o cinema_app cinema_app.cpp core.cpp customer.cpp admin.cpp`
- Logins: `admin / admin123` (admin), `ahmed / pass123` (customer).
- Data is saved in `movies.txt`, `shows.txt`, `bookings.txt`, `users.txt` in the folder you run from. Delete them to reset.

## Qt GUI setup (every member, once)
1. Install Visual Studio with *Desktop development with C++* (you already have it).
2. Install **Qt 6.8 LTS, MSVC 2022 64-bit** plus **Qt Creator** with the Qt Online Installer (default folder, same version for everyone).
3. `git clone https://github.com/abood6356/Cinema_app.git`
4. Qt Creator: File > Open File or Project > `CMakeLists.txt`. Pick the kit *Desktop Qt 6.8.x MSVC2022 64-bit*. Say **no** if it offers to import the CMake presets.
5. Run > Working directory = the repo root (so everyone shares the same data files).
6. Build and run `cinema_gui`: a window with a placeholder page must open. Also build `cinema_console`.

Visual Studio instead of Qt Creator: set the environment variable `CMAKE_PREFIX_PATH` to your Qt kit folder (for example `C:\Qt\6.8.0\msvc2022_64`) before opening the folder. Without Qt the console program still builds; the GUI target is skipped.

## Layout
| Path | What |
|---|---|
| `cinema_app.h`, `core.cpp`, `admin.cpp`, `customer.cpp` | Finished backend (library `cinema_core`). Do not change signatures without telling the team. |
| `cinema_app.cpp` | `main()` of the console program |
| `gui/` | Qt GUI. One class per screen; new files in `gui/` are picked up automatically |
| `gui/appstate.h` | All data in one struct, passed to every screen by reference |
| `gui/messages.h` | `message_for(result)`: one wording for every result code |

## Rules
One branch per person, only edit your own screen's files, call the backend logic functions (`add_movie`, `book_seats`, ...), never the `*_console` ones. After every successful change call the matching `AppState::save_*_file()`.
