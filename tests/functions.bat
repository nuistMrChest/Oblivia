@echo off
setlocal EnableExtensions DisableDelayedExpansion
if "%~1"=="" exit /b 2
set "exe=%~f1"
if not exist "%exe%" exit /b 2
pushd "%~dp0.." || exit /b 2
set "work=%TEMP%\oblivia-%RANDOM%-%RANDOM%"
mkdir "%work%" || goto failed
call :check tests\data\recursion.obl || goto failed
call :check tests\data\order.obl || goto failed
call :check tests\data\references.obl || goto failed
call :check examples\11_external_windows.obl || goto failed
echo Testing REPL
"%exe%" <tests\data\repl.in >"%work%\actual" 2>"%work%\errors" || goto failed
fc tests\data\repl.out "%work%\actual" || goto failed
for %%F in ("%work%\errors") do if not "%%~zF"=="0" goto failed
del "%work%\actual" "%work%\errors"
rmdir "%work%"
popd
echo Windows regression tests passed
exit /b 0

:check
echo Testing %1
"%exe%" "%~1" >"%work%\actual" 2>"%work%\errors" || exit /b 1
fc "tests\data\%~n1.out" "%work%\actual" || exit /b 1
for %%F in ("%work%\errors") do if not "%%~zF"=="0" exit /b 1
exit /b 0

:failed
echo Test failed. See "%work%" for output.
popd
exit /b 1
