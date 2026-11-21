# Require this script to run in a PowerShell session with administrator privileges.
#Requires -RunAsAdministrator

# Treat normally non-terminating errors as terminating errors,
# allowing the catch block below to handle them.
$ErrorActionPreference = 'Stop'

# Attempt the following operations; jump to catch if an operation fails.
try {
    # Set the Windows Event Log service's startup type to Disabled.
    # This changes its startup configuration but does not itself stop it.
    Set-Service -Name 'EventLog' -StartupType Disabled

    # Retrieve the Windows Event Log service and store it in $service.
    $service = Get-Service -Name 'EventLog'

    # Check whether the service is currently anything other than Stopped.
    # The -ne operator means "not equal to."
    if ($service.Status -ne 'Stopped') {

        # Attempt to stop the service.
        # If this fails, raise a terminating error and enter the catch block.
        Stop-Service -Name 'EventLog' -ErrorAction Stop
    }

    # Retrieve the service again to get its updated state.
    # The pipe character (|) passes the result to the next command.
    Get-Service -Name 'EventLog' |

        # Display only the service's name, status, and startup type.
        Select-Object Name, Status, StartType
}

# Handle an error raised by any command inside the try block.
catch {
    # Display the error message.
    # $_ represents the current error; $() inserts its message into the string.
    Write-Warning "Windows could not complete the change: $($_.Exception.Message)"

    # Warn that the startup change might have succeeded before another step failed.
    # This block only displays warnings—it does not automatically undo changes.
    Write-Warning 'The startup type may already be Disabled. Use the restore script below to undo that change.'
}