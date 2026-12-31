@echo off
rem build.cmd REPO OUTDIR [cl options]: build the door with MSVC, sources unchanged
setlocal
set VSLANG=1033
if not defined VCToolsVersion call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
set C=%~f1\platforms\common
set P=%~f1\platforms\win11
if not exist "%~2" mkdir "%~2"
cd /d "%~2" || exit /b 1
del /q *.obj *.lib 2>nul
set F=/nologo /O2 /MT /W4 /D_CRT_SECURE_NO_WARNINGS /D_WINSOCK_DEPRECATED_NO_WARNINGS /D_CRT_NONSTDC_NO_WARNINGS /I"%C%\include" /I"%P%" %3 %4 %5 %6 %7 %8 %9
for %%f in ("%C%\src\*.C") do if /i not "%%~nf"=="YTHOST" if /i not "%%~nf"=="PLATPOS" cl %F% /c "%%f" || exit /b 1
cl %F% /c "%P%\PLATWIN.C" "%C%\utils\YTCON.C" || exit /b 1
lib /nologo /out:ytcore.lib *.obj || exit /b 1
call :prog YT "%C%\src\YTHOST.C" || exit /b 1
for %%p in (YT-INIT:PINIT RMT-INIT:PREGEN YTMAINT:PMAINT PORTNAME:PNAME YTCONFIG:YTCFG LOCAL:YTLOCAL) do for /f "tokens=1,2 delims=:" %%a in ("%%p") do call :prog %%a "%C%\utils\%%b.C" || exit /b 1
exit /b 0
:prog
cl %F% /Fe:%1.EXE /Tc%2 ytcore.lib ws2_32.lib user32.lib
exit /b %errorlevel%
