@echo off
setlocal EnableExtensions DisableDelayedExpansion
if "%~2"=="fail" (
    <nul >&2 set /p "=receipt unavailable"
    exit /b 1
)
set total=0
:read
set value=
set /p value=
if not defined value goto done
set /a total+=value >nul
goto read
:done
echo %~1
echo %total%
echo.
exit /b 0
