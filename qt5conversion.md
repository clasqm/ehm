# ehm: Qt4 to Qt5 conversion report

## Scope

The abandoned Qt4 calculator `ehm` was ported to Qt5 so that it builds on Haiku
with the packages `qt5`, `qt5_devel`, `qt5_tools`, `qt5_script` and
`qt5_script_devel`. The executable is named `ehm_qt5`.

## Build system

`src/ehm.pro` was deleted and replaced by a root `CMakeLists.txt`. It enables
`AUTOMOC` and `AUTOUIC`, links `Qt5::Widgets` (plus `libm` when available) and
produces the `ehm_qt5` target. A `ceviriler` target compiles the `.ts`
catalogues to `.qm` with `lrelease` when it is found, and otherwise copies the
`.qm` files shipped in the repository. Build with
`mkdir build && cd build && cmake .. && make`; `make clean` works, and install
rules are provided but optional. A `.gitignore` excludes `build/`, object files,
moc output and generated `ui_*.h`.

## Source changes

- `src/main.cpp`: Qt4-only includes removed; `QTextCodec::setCodecForCStrings()`
  and `setCodecForTr()` dropped (they no longer exist), leaving only
  `setCodecForLocale("UTF-8")`. Translations are loaded from
  `<application directory>/translations`.
- `src/ehm.h` / `src/ehm.cpp`: helper functions that are not connected to
  signals were moved out of `public slots:`, because Qt5's moc cannot handle
  reference parameters such as `QStringList &`, `bool &` or `QLabel*` in a slot
  signature. The slots that remain are plain `void f()` handlers.
- Combo-box checks: the code compared the *displayed text* of the trigonometry
  and logarithm selectors. Translated labels ("degree", "grados") would have
  broken the unit conversion, so comparisons now use `currentIndex()` through
  the helpers `triTuru()` and `logTuru()`.
- Haiku compliance: the save dialog uses `QDir::homePath()`; no `/usr`, `/etc`
  or `/home` paths are hardcoded.
- Remaining Qt4-isms were limited to header and API cleanups; `.ui` files of
  version 4.0 are accepted unchanged by Qt5 `uic`.

## Languages

The program's source strings are Turkish. Rather than rewriting every string,
English is installed first as a base translator and the catalogue matching the
system locale is layered on top, so anything untranslated falls back to English
instead of Turkish. `ehm_en.ts` (84 entries), `ehm_tr.ts` (identity) and
`ehm_es.ts` were regenerated with `lupdate`, because the shipped `.ts` files
were mis-encoded and their keys never matched. All three catalogues are now
complete (93 entries after the later fixes), with the Spanish one fully
translated.

## Calculation fixes

While porting, the arithmetic engine was audited. Corrected defects include
`cot` dividing by a stale temporary, inverse trigonometry ignoring the
degree/grad setting, `acot` computed as `1/atan`, degree conversion discarded
by pass-by-value, truncated integer power and factorial loops, integer `mod`,
rounding of results and intermediate tokens to six digits, a factorial step
that deleted the following token (hanging the program), operator flags that
were never reset, and state left behind by an unmatched parenthesis or by the
Clear button. Undefined cases — division by zero, logarithms of non-positive
values, negative square roots, out-of-domain inverse trigonometry — now report
an error instead of showing `inf` or `nan`.

## Verification status

The translation chain was verified with `lrelease` and with Qt 5.15 translator
loading, and the source was checked for declaration/definition parity and
balanced blocks. No Haiku build was attempted: compilation is done manually on
Haiku, and any remaining errors are fixed from the reported output.
