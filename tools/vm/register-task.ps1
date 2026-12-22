# Registers lane B's driver as the scheduled task "ogp4-driver": it starts with the machine and runs without a login.
# Reads the Windows password from standard input, so that it is on no command line and in no file (docs/VM.md).
param([int]$Workers = 6)
$pw = [Console]::In.ReadLine()
$arg = "-NoProfile -ExecutionPolicy Bypass -File C:\ogp4\tools\vm\start-driver.ps1 -Workers $Workers"
$act = New-ScheduledTaskAction -Execute powershell.exe -Argument $arg -WorkingDirectory C:\ogp4
$set = New-ScheduledTaskSettingsSet -ExecutionTimeLimit ([TimeSpan]::Zero) -MultipleInstances IgnoreNew -RestartCount 3 -RestartInterval (New-TimeSpan -Minutes 5)
Register-ScheduledTask -Force -TaskName ogp4-driver -Action $act -Trigger (New-ScheduledTaskTrigger -AtStartup) -Settings $set -User "$env:COMPUTERNAME\$env:USERNAME" -Password $pw | Select-Object TaskName, State
