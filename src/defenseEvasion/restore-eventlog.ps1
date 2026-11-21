#Requires -RunAsAdministrator
$ErrorActionPreference = 'Stop'

Set-Service -Name 'EventLog' -StartupType Automatic
Start-Service -Name 'EventLog'

Get-Service -Name 'EventLog' |
    Select-Object Name, Status, StartType