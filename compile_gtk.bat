@echo off
echo ========================================
echo  Compilation de GestionStock GTK4
echo ========================================
echo.

REM Verifier si nous sommes dans MSYS2
where pkg-config >nul 2>&1
if %errorlevel% neq 0 (
    echo ERREUR: pkg-config non trouve!
    echo Veuillez lancer ce script depuis MSYS2 MinGW 64-bit
    echo.
    pause
    exit /b 1
)

echo [1/3] Verification des dependances...
pkg-config --exists gtk4 sqlite3 cairo cairo-pdf
if %errorlevel% neq 0 (
    echo ERREUR: Dependances manquantes!
    echo Installez-les avec: pacman -S mingw-w64-x86_64-gtk4 mingw-w64-x86_64-sqlite3 mingw-w64-x86_64-cairo
    echo.
    pause
    exit /b 1
)
echo    OK - Toutes les dependances sont installees

echo.
echo [2/3] Compilation en cours...
make -f Makefile.gtk
if %errorlevel% neq 0 (
    echo.
    echo ERREUR: La compilation a echoue!
    echo.
    pause
    exit /b 1
)

echo.
echo [3/3] Compilation terminee avec succes!
echo.
echo ========================================
echo  Lancement de l'application...
echo ========================================
echo.

REM Lancer l'application
GestionStockGTK.exe

pause
