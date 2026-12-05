# Sets up this terminal for building Robin: puts MSBuild and the MSVC tools (cl, link) on PATH,
# the same as "Developer PowerShell for VS 2026" does. Run it once per terminal: .\dev_env.ps1

$ErrorActionPreference = "Stop"

$vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
# Projects use the v145 toolset, which only VS 2026 (version 18) has. -latest picks one install if several match.
$vs_path = & $vswhere -latest -version "[18.0,19.0)" -products * -requires Microsoft.Component.MSBuild -property installationPath
if (-not $vs_path) { throw "Visual Studio 2026 with C++ tools not found" }

# VS's own setup scripts call vswhere by name, so it must be on PATH.
$env:Path += ";${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer"
Import-Module "$vs_path\Common7\Tools\Microsoft.VisualStudio.DevShell.dll"
Enter-VsDevShell -VsInstallPath $vs_path -SkipAutomaticLocation -DevCmdArguments "-arch=x64 -host_arch=x64" | Out-Null

Write-Host "VS 2026 build tools ready. Build: msbuild Robin.slnx -p:Configuration=Debug -p:Platform=x64 -m"
