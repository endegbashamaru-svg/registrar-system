University Course Registration, Prerequisite & Transcript Engine

Compiler: g++ (C++17)

QUICK START (Windows): extract the zip, then double-click run.bat
It compiles and runs the program. It falls back to C++11 on old compilers.

Dev-C++: open registrar.dev and press F11.

Manual method:
Build (run inside this folder):
    g++ -std=c++17 -Wall main.cpp utils.cpp files.cpp registrar.cpp academic.cpp -o registrar
Run:
    Windows:  registrar.exe
    Linux:    ./registrar
Run it from this folder so it finds the .dat files.

Sample logins
    admin / admin123
    s1001 / pass1001   (passed CoSc1012)
    s1002 / pass1002   (no courses yet)

To reset the data, delete all .dat files; they are recreated on the next run.
Sample names, courses and IDs are made up for testing.
