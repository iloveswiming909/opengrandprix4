# First half of the rented machine's setup (docs/VM.md): Python, Git, the C++ build tools and Claude Code.
$ErrorActionPreference='Continue'; $ProgressPreference='SilentlyContinue'
[Net.ServicePointManager]::SecurityProtocol='Tls12'
mkdir C:\setup -Force | Out-Null; cd C:\setup
Invoke-WebRequest https://www.python.org/ftp/python/3.12.10/python-3.12.10-amd64.exe -OutFile py.exe
Start-Process .\py.exe -Wait -ArgumentList '/quiet InstallAllUsers=1 PrependPath=1 Include_launcher=0 TargetDir=C:\Python312'
"python: $(C:\Python312\python.exe --version)"
$rel=Invoke-RestMethod https://api.github.com/repos/git-for-windows/git/releases/latest
$u=($rel.assets | ? name -match '^Git-.*-64-bit\.exe$' | select -First 1).browser_download_url
Invoke-WebRequest $u -OutFile git.exe
Start-Process .\git.exe -Wait -ArgumentList '/VERYSILENT /NORESTART /NOCANCEL /SP- /SUPPRESSMSGBOXES'
"git: $(& 'C:\Program Files\Git\cmd\git.exe' --version)"
Invoke-WebRequest https://aka.ms/vs/17/release/vs_buildtools.exe -OutFile vs.exe
$p=Start-Process .\vs.exe -Wait -PassThru -ArgumentList '--quiet --wait --norestart --nocache --add Microsoft.VisualStudio.Workload.VCTools --includeRecommended'
"vs exit: $($p.ExitCode)"
dir 'C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Tools\MSVC' | select -Expand Name
& ([scriptblock]::Create((irm https://claude.ai/install.ps1))) 2.1.355
"claude: $(& "$env:USERPROFILE\.local\bin\claude.exe" --version)"
[Environment]::SetEnvironmentVariable('Path',[Environment]::GetEnvironmentVariable('Path','User')+";$env:USERPROFILE\.local\bin",'User')
"free GB: $([math]::Round((Get-PSDrive C).Free/1GB,1))"
"INSTALL DONE"
