@echo off
setlocal EnableExtensions
set "QEMU_URL=https://qemu.weilnetz.de/w64/qemu-w64-setup-20261201.exe"
set "QEMU_SHA512=ff4f511e5807c0d6ea4138f0c2b1299506ab40f8bf4cb77dd80b3afa7dd603e24aed97a34639b610ae340d60bddeb0257462695d83e76a8abeb253662485111f"
set "QEMU_FILE=%TEMP%\qemu-w64-setup-20261201.exe"

echo FadalOS: downloading the official QEMU Windows x64 installer...
powershell.exe -NoProfile -ExecutionPolicy Bypass -Command "$ProgressPreference='SilentlyContinue'; Invoke-WebRequest -Uri '%QEMU_URL%' -OutFile '%QEMU_FILE%'"
if errorlevel 1 (
  echo Download failed. Open https://www.qemu.org/download/ and install QEMU Windows x64 manually.
  pause
  exit /b 1
)

for /f "tokens=1" %%H in ('powershell.exe -NoProfile -ExecutionPolicy Bypass -Command "(Get-FileHash -Algorithm SHA512 -LiteralPath '%QEMU_FILE%').Hash.ToLower()"') do set "ACTUAL_SHA512=%%H"
if /i not "%ACTUAL_SHA512%"=="%QEMU_SHA512%" (
  echo QEMU installer checksum mismatch. The downloaded file was removed.
  del /q "%QEMU_FILE%" >nul 2>nul
  pause
  exit /b 1
)

echo Checksum verified. Starting QEMU installer; approve the Windows UAC prompt if shown.
start /wait "QEMU installer" "%QEMU_FILE%"
if errorlevel 1 (
  echo QEMU installer returned an error. You can retry this helper or install manually.
  pause
  exit /b 1
)

echo QEMU installation finished. Run FadalWatch.exe again.
pause
