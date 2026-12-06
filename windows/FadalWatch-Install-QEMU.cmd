@echo off
setlocal EnableExtensions
set "QEMU_URL=https://qemu.weilnetz.de/w64/qemu-w64-setup-20261201.exe"
set "QEMU_SHA512=ff4f511e5807c0d6ea4138f0c2b1299506ab40f8bf4cb77dd80b3afa7dd603e24aed97a34639b610ae340d60bddeb0257462695d83e76a8abeb253662485111f"
set "QEMU_FILE=%TEMP%\qemu-w64-setup-20261201.exe"
set "BUNDLED_QEMU=%~dp0qemu-w64-setup-20261201.exe"

if exist "%BUNDLED_QEMU%" (
  echo FadalOS: using the bundled official QEMU installer...
  copy /y "%BUNDLED_QEMU%" "%QEMU_FILE%" >nul
) else if exist "%QEMU_FILE%" (
  echo FadalOS: checking the cached QEMU installer...
) else (
  echo FadalOS: downloading the official QEMU Windows x64 installer (about 196 MB)...
  echo FadalOS: download progress will be shown below; this may take several minutes.
  where curl.exe >nul 2>nul
  if not errorlevel 1 (
    curl.exe -L --fail --retry 3 --retry-delay 3 --progress-bar -o "%QEMU_FILE%" "%QEMU_URL%"
  ) else (
    powershell.exe -NoProfile -ExecutionPolicy Bypass -Command "$ProgressPreference='Continue'; Invoke-WebRequest -UseBasicParsing -Uri '%QEMU_URL%' -OutFile '%QEMU_FILE%'"
  )
  if errorlevel 1 (
    echo Download failed. Check the Internet connection and run this helper again.
    echo Manual source: https://www.qemu.org/download/
    pause
    exit /b 1
  )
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
