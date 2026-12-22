# Second half of the rented machine's setup (docs/VM.md): repository, Python packages, scheduled task.
# Needs repo.bundle, data.tgz and gp4re.sqlite in C:\setup, and the tools from install.ps1.
param([string]$Branch = 'checkpoint/laneb-vm-01')
$git = 'C:\Program Files\Git\cmd\git.exe'
if (-not (Test-Path C:\ogp4)) { & $git clone -q -b $Branch C:\setup\repo.bundle C:\ogp4 }
Set-Location C:\ogp4
New-Item -Force -ItemType Directory state, build\laneb, build\scratch, build\vm | Out-Null
tar -xzf C:\setup\data.tgz -C C:\ogp4
if (-not (Test-Path state\gp4re.sqlite)) { Copy-Item C:\setup\gp4re.sqlite state\gp4re.sqlite }
if (-not (Test-Path .venv)) { C:\Python312\python.exe -m venv .venv }
.venv\Scripts\python.exe -m pip install -q --disable-pip-version-check pefile==2024.8.26 capstone==5.0.9 unicorn==2.1.4 psutil==7.2.2
.venv\Scripts\python.exe -m gp4re status
