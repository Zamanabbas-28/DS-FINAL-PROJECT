@echo off
cd /d "%~dp0.."
if not exist Dataset\build mkdir Dataset\build
if not defined VSCMD_VER call "%ProgramFiles%\Microsoft Visual Studio\18\Insiders\VC\Auxiliary\Build\vcvars64.bat"
cl /nologo /EHsc /O2 /std:c++17 /W4 /Fo:Dataset\build\ /Fe:Dataset\build\ParkSync.exe Main.cpp AVL_Tree.cpp HashTableAndQueue.cpp Unsorted_Array.cpp
