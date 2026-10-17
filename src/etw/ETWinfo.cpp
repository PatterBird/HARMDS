#include "../Microsoft.O365.Security.Krabsetw.4.4.2/lib/native/include/krabs.hpp"
#include "./session.h"
#include <iostream>
#include <memory>
#include <atomic>

using namespace krabs;

//void formatResults(const EVENT_RECORD& record, const trace_context& trace_context);

void StartEtwSession() {
	user_trace windowsTrace(L"MicrosoftWindowsWLANAutoConfig");
	provider<> windowsTraceProvider(L"Microsoft-Windows-WLAN-AutoConfig");

	windowsTraceProvider.any(8001); // AcmConnectionSuccess
	windowsTraceProvider.add_on_event_callback([](const EVENT_RECORD& record, const trace_context& trace_context) {
		formatResults(record, trace_context);
		});

	windowsTrace.enable(windowsTraceProvider);
	windowsTrace.start();
}

void formatResults(const EVENT_RECORD& record, const trace_context& trace_context) {
	// SSID, etc info...
    krabs::schema schema(record, trace_context.schema_locator);
    krabs::parser parser(schema);

    SYSTEMTIME st;

    if (schema.event_id() == 8001) {    // Grabs sucessful wireless auth SSIDs

        auto eventName = parser.parse<wchar_t>(schema.task_name());
        auto ssid = parser.parse<std::wstring>(L"SSID");
        auto profileName = parser.parse<std::wstring>(L"ProfileName");
    }
}

void StopEtwSession() {
	// idk yet
}