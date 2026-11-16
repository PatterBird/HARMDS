# HARMDS - Keylogger

HARMDS is a post exploitation keylogger designed to target x64 Windows systems. It primarily utilizes WinAPIs and ETW to interact with the system in ways similar to less educationally inclined malware. The goal of this project is twofold: 
1. Learn to build custom Windows specific malware that interacts with various components of the OS.
2. Map the actions and features HARMDS uses so others can use the program to identify TTPs and possible IOCs left behind by malware. *(i.e. it may be used as reverse engineering or threat detection practice in an isolated environment)*

***Note 1:*** *This project was developed for BYU's CYBER 344 course, and it is for educational use only. The developers assume no responsibility or liability for any and all damages resulting from, or in connection to, the information contained in this README or source code. Its use is strictly for educational purposes only.*

***Note 2:*** *For those who would like to "see" HARMDS operate, kernel debug messages are added to the project so you can trace what the project is doing at a given moment. Tools such as WinDbg or DebugView (example seen below) may be used to view the messages real time.*

![Layout](./img/debugmsg.png)

<sub><i>Figure 1. DebugView from Sysinternals showing the debug messages from HARMDS in real time.</i></sub>

### Project Code Layout

The general program structure is as follows. 

```
src/
├── Microsoft.O365.Security.Krabsetw.4.4.2
│   ├── Microsoft.O365.Security.Krabsetw.4.4.2.nupkg
│   ├── Readme.md
│   ├── build
│   └── lib
├── defenseEvasion
│   ├── disableEtw.cpp
│   ├── evasion.h
│   └── logBlocker.cpp
├── etw
│   ├── ETWinfo.cpp
│   └── session.h
├── exfiltration
│   └── exfil.h
├── main.cpp
├── persistence
│   ├── persist.cpp
│   └── persist.h
└── sharedInfo
    ├── sharedStructs.cpp
    └── sharedStructs.h
```

#### Instalation & Compatability

This project was built using VS 2022 with the ISO C++20 Standard (/std:c++20). The program can be compiled and run
on modern x64 windows systems. Administrative privileges are required.

### Understanding ETW's Role

***NOTE:*** *This project uses the KrabsETW wrapper developed by Microsoft.*

Event Tracing for Windows (ETW) is a built in robust event monitoring tool. Applications, such as Event Viewer and Resource monitor, use ETW to log information about the system for security and debugging purposes. ETW can grab almost all information about what is happening on the Windows system, and for HARMDS this is very useful as ETW provides a legitment & easy way to siphon this information for malicious purposes. Below is a simple diagram describing the ETW section of the program.

![Layout](./img/Flowlayout.png)

<sub><i>Figure 2. High level overview of how HARMDS gets information from ETW.</i></sub>

ETW is also flickered to prevent other programs from logging certain HARMDS actions by modifying the ntdll.dll!EtwEventWrite function, which is used by the OS to write out ETW telemetry. This is a part of the program's defense evasion techniques.

![Layout](./img/etwSilenced.png)

<sub><i>Figure 3. High level overview of how HARMDS tampers ETW logging.</i></sub>

### Understanding WinAPI's Role

***NOTE:*** *The <windows.h> header is needed to use WinAPIs.*

Windows usermode applications cannot directly call systemcalls, instead WInAPIs are used to act as a messenger between the program and kernel.

![API flow](./img/apiFlow.png)

<sub><i>Figure 4. Diagram Showing how APIs operate from usermode to kernel mode.</i></sub>

Windows APIs provide greater access to the OS as a programmer. For this project's purposes this means that HARMDS can access specific Windows functions with an API call, such as generating the disclaimer message box as shown below.

![WinBox API in use](./img/disclaimer.png)

<sub><i>Figure 5. Winbox API used to show the introductory disclaimer message.</i></sub>

Of course, APIs are not limited to creating message boxes. Taking a peek at the compiled executable, it is easy to see that these APIs can be used to carry out more nefarious actions such as hiding the application from the user's screen.

![FreeConsole in WinDbg](./img/kernelFreeConsole.png)

<sub><i>Figure 6. WinDbg being used to see the FreeConsole() call.</i></sub>

Practially everything that happens in a Windows environment uses these APIs. APIs provide a stable & well documented way to talk to the OS, which is why they are used.

### Feature Breakdown

Many of these features are mapped to the [MITRE ATT&CK framework](https://attack.mitre.org/) to help understand the actions HARMDS takes.

#### Persistence

| Name | Description | MITRE ATT&CK Technique  |
|---|---|---|
|Boot or Logon Autostart Execution: Registry Run Keys / Startup Folder| The program will add a Registry run key under multiple hives| T1547.001 |
|Create Account: Local Account| Adding a second account that will continue the program or have acess to start or restart a persistence mechanism | T1136.001 |
||||

#### Defense Evasion & Stealth

Defense evasion and steath is critical in keeping users or defensive controls from finding HARMDS and terminating it. By hiding the program and spoofing its metadata HARMDS is more likely to maintain persistence.

**Evasion**

| Name | Description | MITRE ATT&CK Technique  |
|---|---|---|
|Hide Artifacts|  The malware is hidden from user view by concealing the window generated by the program with FreeConsole()| T1564.003 |
|Masquerading| Part of the program's metadata is spoofed to make it appear legitement if a user were to look at the program's properties| T1036.005 |
|TODO: Block EventViewer Logs|| T1685.001 |
|Living off the Land| ETW is used to grab information regarding connected network SSIDs. ETW is a legitement Microsoft tool that is commonly utilized in Windows environments, so using ETW provides a layer of legitemency as opposed to creating a provider from scratch to query this information.|T1218|
||||

![Spoofed program metadata](./img/metadataPage.png)

<sub><i>Figure 7. Screenshot of partially spoofed metadata shown in the "Properties" tab of the executable.</i></sub>

#### Exfiltration

| Name | Description | MITRE ATT&CK Technique  |
|---|---|---|
||||
||||

## Final Notes
![HARMDS logo](./img/HARMDSlogo.png)
