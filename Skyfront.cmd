@echo off
setlocal DisableDelayedExpansion
cd /d "%~dp0" || exit /b 1
rem Parse this block before Git can replace the launcher itself.
(
    if exist ".git" if /i not "%~1"=="--local" (
        where git.exe >nul 2>nul
        if errorlevel 1 (
            echo Git fehlt. Starte lokalen Stand.
        ) else (
            git -c "alias.skyfront-sync=!sh Tools/SyncMain.sh" skyfront-sync
            if errorlevel 1 (
                echo Update fehlgeschlagen. Bitte Git-Status pruefen.
                pause
                exit /b 1
            )
        )
    )
    call Tools\StartWindows.cmd
    if errorlevel 1 (
        echo Skyfront konnte nicht starten. Siehe Meldungen oben und README.md.
        pause
        exit /b 1
    )
    exit /b 0
)
