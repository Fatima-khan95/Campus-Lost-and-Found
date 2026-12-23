# Campus Lost & Found

A desktop application built with **C++ and Qt (Widgets)** for **Bahria University** students.
Students who find an item on campus can report it, and owners can search for their lost item, collect it and mark it as claimed.

> First semester Computer Programming (CP) lab project.

## Features

- **Home page:** welcome message, how it works, quick buttons and the 5 most recently reported items
- **Report Found Item:** name, category, place, description, finder name and contact (with input validation); report date is added automatically
- **Search / Collect Item:** search by name, category or place, and filter by All / Available / Claimed
- **Mark as Claimed:** saves the owner's name or enrollment number and the claim date
- **Delete claimed items:** a red *Delete* button appears in the row of every claimed item, plus *Delete Item* and *Clear All Claimed* buttons (always with a confirmation)
- **Item details:** double-click any item to see its full details
- **Statistics:** dashboard cards (Total / Available / Claimed), category-wise table and recovery rate bar
- **Help / FAQ** and **About** pages
- **Data saved in a text file** (`items.txt`), so records stay after closing the app

## Project structure

| File | Purpose |
|------|---------|
| `CampusLostFound.pro` | Qt project file |
| `main.cpp` | Program entry point |
| `mainwindow.h` / `mainwindow.cpp` | GUI and application logic |
| `item.h` | `Item` struct (data of one item) |
| `resources.qrc` | Qt resource file (logo) |
| `logo.png` | Bahria University logo (PNG format) |

## How to run

1. Install **Qt 6** with **Qt Creator** (MinGW 64-bit kit) from [qt.io](https://www.qt.io/download-open-source).
2. Open `CampusLostFound.pro` in Qt Creator and select the **Desktop Qt MinGW 64-bit** kit.
3. Click **Build > Clean All**, then **Build > Run qmake**.
4. Press **Run** (Ctrl+R).

## How to use

1. **Found something?** Open *Report Found Item*, fill in the details and press *Submit Item*.
2. **Lost something?** Open *Search / Collect Item* and search for it.
3. After the owner collects the item, select it and press *Mark as Claimed*.
4. To keep the list clean, press the *Delete* button in the claimed item's row, or *Clear All Claimed*.

## Customize the About page

Edit these lines at the top of `mainwindow.cpp`:

```cpp
static const QString DEVELOPER  = "Your Name";
static const QString ENROLLMENT = "01-xxxxxx-xxx";
static const QString COURSE     = "Computer Programming (CP) - Lab Project";
static const QString INSTRUCTOR = "Instructor Name";
```

## Tech

C++17 · Qt Widgets · File handling

## Author

Your Name - Bahria University
