# HARMDS

***Note:*** *This project was developed for the CYBER 344 BYU course and it is for educational use only. The developers assume no responsibility or liability for any and all damages resulting from, or in connection to, the information contained in this README or source code.*

HARMDS is a proof of concept keylogger tool designed to target x64 Windows systems. It utilizes WinAPIS and ETW to interact with the system and siphon information "legitimently".

**-- Supported & Tested Windows Versions --**

| Windows OS | Supported | Known Issues |
|---|---|---|
| Windows Server 2016 | Y/N/? | ? |
| Windows Server 2019 | Y/N/? | ? |
| Windows Server 2022 | Y/N/? | ? |
| Windows Server 2025 | Y/N/? | ? |
| Windows 10 Pro | Y/N/? | ? |
| Windows 11 Pro | Y/N/? | ? |
| Windows 10 Home | Y/N/? | ? |
| Windows 11 Home | Y/N/? | ? |

<br style="clear: both;">

## What this Project Does

HARMDS uses built in Windows functions and APIs to ....

<image/diagram of program flow>

### Feature Breakdown

#### Instalation & Compatability

HARMDS...

#### Living off the Land

#### Persistence

// registry keys

#### Defense Evasion

// spoof metadata info??

#### Exfiltration

## Understanding the Project Layout

The general program structure is as follows. 

```
tree of project structure
```

## Understanding ETW

***NOTE:*** *This project uses the KrabsETW wrapper developed by Microsoft.*

Event Tracing for Windows (ETW) is a built in robust event monitoring tool. Applications, such as Event Viewer and Resource monitor, use ETW to log information about the system for security and debugging purposes. ETW can grab almost all information about what is happening on the Windows system, and for HARMDS this is very useful as ETW provides a legitment & easy way to siphon this information for malicious purposes.

## Understanding WinAPIs

***NOTE:*** *The <windows.h> header is needed to use WInAPIs.*

Windows APIs. They are fun, super fast, and provide greater access to the OS as a programmer.

Windows usermode applications cannot directly call systemcalls, instead WInAPIs are used to act as a messenger between the program and kernel.

## Final Notes
