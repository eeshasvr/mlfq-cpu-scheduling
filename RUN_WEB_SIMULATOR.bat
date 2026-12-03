@echo off
title MLFQ CPU SCHEDULER - Web Application
echo ============================================================
echo           Launching MLFQ CPU Scheduling Simulator           
echo ============================================================
echo.
echo Opening index.html in your default web browser...
start "" "%~dp0index.html"
echo.
echo Done! The web application should now be open in your browser.
timeout /t 3 >nul
exit
