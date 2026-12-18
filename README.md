# Project Skyfront
Eigenständige Flugsimulation für Windows. Erstes Ziel ist die Platzrunde mit dem SF-22 Ghost.
Stand und Startvoraussetzungen siehe PROJECT_STATUS.md. Die vollständige Vorgabe liegt in Documentation/Projektuebergabe.md.

## Wiederherstellung
Mit git log --oneline einen Stand wählen. Mit git worktree add --detach D:\GameDev\SkyfrontRestore <Commit-ID> in einen freien Ordner auschecken. Lokale LFS-Objekte müssen vorhanden sein. Git ersetzt kein externes Backup.
UE 5.7 C++-Grundprojekt vorbereitet. Nach Installation in PowerShell .\Tools\BuildEditor.ps1 ausführen, anschließend Unreal\Skyfront\Skyfront.uproject öffnen. Die leere Entry-Karte dient dem ersten Starttest.
