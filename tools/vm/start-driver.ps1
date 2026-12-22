# Starts lane B with Claude workers alone, on the rented machine (docs/VM.md). Run by the scheduled task "ogp4-driver".
param([int]$Workers = 6, [string]$Until = '2027-01-04T00:00')
$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
Set-Location $root
$env:Path = "C:\Python312;C:\Python312\Scripts;C:\Program Files\Git\cmd;C:\Program Files\Git\bin;$env:USERPROFILE\.local\bin;$env:Path"
$env:PWD = $root
$env:PYTHONUNBUFFERED = '1'
New-Item -Force -ItemType Directory build\laneb | Out-Null
$log = "build\laneb\driver-$(Get-Date -Format yyyyMMdd-HHmmss).log"
& cmd /c "`"$root\.venv\Scripts\python.exe`" tools\laneb_driver.py --backend claude --workers $Workers --max-workers $Workers --claude-max-workers $Workers --claude-until $Until > $log 2>&1"
