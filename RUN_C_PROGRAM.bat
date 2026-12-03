@echo off
setlocal EnableDelayedExpansion
title MLFQ CPU SCHEDULER - C Implementation
cd /d "%~dp0"

echo ============================================================
echo      MULTILEVEL FEEDBACK QUEUE (MLFQ) - C SIMULATOR         
echo           B.Tech Operating Systems End-Semester             
echo ============================================================
echo.

:: Check for native Windows GCC
where gcc >nul 2>&1
if %ERRORLEVEL% equ 0 (
    echo [OK] Found Windows GCC compiler.
    echo Compiling mlfq.c...
    gcc -Wall -Wextra mlfq.c -o mlfq.exe
    if %ERRORLEVEL% equ 0 (
        echo Compilation successful! Running program...
        echo.
        mlfq.exe
        goto done
    ) else (
        echo [ERROR] Compilation failed.
        goto done
    )
)

:: Check for WSL (Windows Subsystem for Linux) with GCC
where wsl >nul 2>&1
if %ERRORLEVEL% equ 0 (
    echo [OK] Using GCC compiler via WSL...
    echo Compiling mlfq.c...
    wsl gcc -Wall -Wextra mlfq.c -o mlfq
    if %ERRORLEVEL% equ 0 (
        echo Compilation successful! Running program...
        echo.
        wsl ./mlfq
        goto done
    ) else (
        echo [ERROR] Compilation via WSL failed.
        goto done
    )
)

:: Fallback if neither found
echo [!] Neither GCC nor WSL was detected on your system.
echo.
echo You can run this program using an online C compiler:
echo 1. Open: https://www.onlinegdb.com/online_c_compiler
echo 2. Copy code from 'mlfq.c' and click 'Run'.
echo.
echo Or run the interactive web version by double-clicking 'RUN_WEB_SIMULATOR.bat'.
echo.

:done
echo.
echo ============================================================
echo Execution finished.
pause
