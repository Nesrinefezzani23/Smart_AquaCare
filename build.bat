@echo off
cd /d "c:\Users\admab\OneDrive\Bureau\4sleam\calcul emb\sc1+2\AquaCare\Debug"

REM Find ARM GCC compiler from STM32CubeIDE
setlocal enabledelayedexpansion
for /d %%i in ("C:\ST\STM32CubeIDE_*\STM32CubeIDE\plugins\com.st.stm32cube.ide.mcu.externaltools.gnu-arm*") do (
    set "ARM_TOOLS=%%i\tools\bin"
)

REM Check if found
if not exist "!ARM_TOOLS!\arm-none-eabi-gcc.exe" (
    echo ARM GCC not found!
    exit /b 1
)

echo Using ARM GCC from: !ARM_TOOLS!

REM Update PATH with ARM tools
set "PATH=!ARM_TOOLS!;%PATH%"

REM Clean and build
echo Cleaning...
make clean

echo Building...
make

pause
