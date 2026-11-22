# ehm

A Calculator - QT5 conversion

An abandoned qt4 project forked from https://code.google.com/archive/p/ehm,
ported to Qt5 so that it builds on the Haiku Operating System. The resulting
executable is called `ehm_qt5`.

## Building

Requires `qt5_devel` (only Qt5 Core, Gui and Widgets are used).

    mkdir build && cd build
    cmake ..
    make

`make clean` removes the build output. Translations in `src/translations/`
are copied into `build/translations/` and loaded from the executable's
directory at runtime.
