#include <Windows.h>
#include <thread>
#include "./defenseEvasion/evasion.h"
#include "./exfiltration/exfil.h"
#include "./persistence/persist.h"

BOOL disclaimer() {
	int alert = MessageBox(NULL, L"This project was developed for the CYBER 344 BYU course and it is for educational use only. This project is not intended to be used for malicious purposes and the creators assumer no responsibilities for any damages or incidents that occur. By clicking 'yes' you agree with this statement and allow the program to run on this device. If 'no' is selected the program will terminate.", L"DISCLAIMER", MB_YESNO | MB_ICONSTOP | MB_TOPMOST);
	if (alert == IDNO) {
		MessageBox(NULL, L"Understood. The request will be honored.", L"HARMDS TERMINATE", MB_OK);
		return FALSE;
	}
	return TRUE;
}

int main() {
	// Backgrounds the terminal screen so it is less visible to a user
	FreeConsole(); 

	// Shows disclaimer and user chooses to agree or not
	BOOL result = 0;
	std::thread disclaim([&result]{ result = disclaimer(); });
	disclaim.join();
	if (result == FALSE) {
		goto noAgree;
	}

	// Startup sequence

	// text. ToDo: Figure out the order of events

	// Shutdown sequence for agreeing with the disclaimer

	return 0;

	// Shutdown sequence for NOT agreeing with the disclaimer
noAgree:
	return 0;
}