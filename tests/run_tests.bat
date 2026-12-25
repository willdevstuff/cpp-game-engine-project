@echo off
rem Builds and runs the unit tests
setlocal
cd /d "%~dp0"
for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -property installationPath`) do set "VSPATH=%%i"
call "%VSPATH%\VC\Auxiliary\Build\vcvars32.bat" >nul 2>nul
if not exist build mkdir build
cl /nologo /EHsc /W4 /Fobuild\ /Febuild\AngleUtilsTests.exe AngleUtilsTests.cpp || exit /b 1
"%~dp0build\AngleUtilsTests.exe"
exit /b %errorlevel%