# ehm

Emre'nin Hesap Makinesi (Emre's Calculator) is a calculator with many functions

An abandoned qt4 project forked from https://code.google.com/archive/p/ehm,
ported to Qt5 so that it builds on the Haiku Operating System.

## Building

Requires `qt5_devel`. `qt5_tools` is used when present, to compile the
translation catalogues.

    mkdir build && cd build
    cmake ..
    make

`make clean` removes the build output.

## Languages

The application is built for English by default: `ehm_en.qm` is always
installed as the base catalogue, and the catalogue matching the system locale
(Turkish, Spanish) is layered on top of it. Any string a locale catalogue does
not translate falls back to English.

Translation catalogues live in `src/translations/`. If `lrelease` is found at
configure time the `.qm` files are compiled from the `.ts` sources during the
build; otherwise the `.qm` files shipped in the repository are copied into
`build/translations/`. To refresh a catalogue after changing the sources:

    lrelease src/translations/ehm_en.ts -qm src/translations/ehm_en.qm
