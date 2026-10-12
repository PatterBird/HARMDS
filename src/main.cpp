#include <Windows.h>

void disclaimer() {
	MessageBox(NULL, L"This project was developed for the CYBER 344 BYU course and it is for educational use only. This project is not intended to be used for malicious purposes and the creators assumer no responsibilities to any damages or incidents that occur.", L"DISCLAIMER", MB_OK | MB_ICONSTOP | MB_TOPMOST);
}

int main() {
	disclaimer();

	// Startup sequence

	// text

	// Shutdown sequence

	return 0;
}