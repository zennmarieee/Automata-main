@echo off
echo Building Formal Languages & Automata Simulator...
echo.

if exist build rmdir /s /q build
mkdir build
cd build

echo Configuring with CMake...
cmake .. || goto :error

echo.
echo Building project...
cmake --build . || goto :error

echo.
echo Build successful!
echo Executable: build\FormalLanguagesAutomata.exe
goto :end

:error
echo.
echo Build failed!
cd ..
exit /b 1

:end
cd ..
pause

