@echo off
setlocal EnableDelayedExpansion
title MLFQ CPU SCHEDULER - Project Launcher
cd /d "%~dp0"

:menu
cls
echo =======================================================================
echo               MLFQ CPU SCHEDULER - MASTER LAUNCHER                     
echo        B.Tech Computer Science - Operating Systems Project             
echo =======================================================================
echo.
echo Please select what you would like to run:
echo.
echo   [1] Launch Interactive Web Simulator (Browser GUI & Visual Queues)
echo   [2] Compile and Run C Program (mlfq.c in Terminal)
echo   [3] Open Quickstart Guide (README.md)
echo   [4] Open Academic Project Report (PROJECT_REPORT.md)
echo   [5] Exit
echo.
echo =======================================================================
set /p choice="Enter your choice (1-5): "

if "%choice%"=="1" goto launch_web
if "%choice%"=="2" goto launch_c
if "%choice%"=="3" goto open_readme
if "%choice%"=="4" goto open_report
if "%choice%"=="5" exit
echo.
echo Invalid selection. Please enter a number between 1 and 5.
timeout /t 2 >nul
goto menu

:launch_web
echo.
echo Launching Web Simulator in your default browser...
start "" "%~dp0index.html"
echo Opened successfully!
timeout /t 2 >nul
goto menu

:launch_c
echo.
call "%~dp0RUN_C_PROGRAM.bat"
goto menu

:open_readme
echo.
echo Opening README.md...
start "" "%~dp0README.md"
goto menu

:open_report
echo.
echo Opening PROJECT_REPORT.md...
start "" "%~dp0PROJECT_REPORT.md"
goto menu
