Tests for the fix/... branches.  Windows, Visual Studio C++ tools and Python 3.
cc.cmd and build.cmd hold the path of vcvars64.bat, change it if yours differs.

  cd tests
  .\cc.cmd /O2 fakeclock.c              a made-up clock for repeatable runs
  .\build.cmd REPO BUILD                all programs of a checkout, with MSVC
  python mkgame.py REPO BUILD GAME      the test game, made with unchanged code
  python fixtests\run_core.py REPO BUILD GAME CHECK...    single game steps
  python fixtests\run_prog.py BUILD GAME CHECK...         whole programs
  python fixtests\play.py GAME 22 6 BUILD1 BUILD2         same keys, same screens?

Use full paths.  CHECK is the name of the branch without fix/, but for
fix/loop-limits the checks are loop-course and loop-spy (run_core.py).
Every check fails with the unchanged source and passes with its branch.
