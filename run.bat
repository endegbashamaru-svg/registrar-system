@echo off
rem Double-click to compile and run the project
cd /d "%~dp0"

rem If g++ is not already available, look in the usual Dev-C++ / CodeBlocks folders
where g++ >nul 2>nul && goto build
set "PATH=%PATH%;%ProgramFiles(x86)%\Dev-Cpp\MinGW64\bin;%ProgramFiles%\Dev-Cpp\MinGW64\bin;%ProgramFiles%\CodeBlocks\MinGW\bin;%ProgramFiles(x86)%\CodeBlocks\MinGW\bin;C:\MinGW\bin"
where g++ >nul 2>nul && goto build
echo g++ compiler not found. See README.txt for other ways to run.
pause
exit /b 1

:build
set "SRC=main.cpp utils.cpp files.cpp registrar.cpp academic.cpp"
echo Compiling, please wait...
g++ -std=c++17 %SRC% -o registrar.exe 2>nul && goto run
rem Older compilers do not know C++17
g++ -std=c++11 %SRC% -o registrar.exe && goto run
echo Compilation failed.
pause
exit /b 1

:run
cls
registrar.exe
pause
