#include <windows.h>
#include <evntrace.h>

void StopTraceByName(LPCWSTR sessionName) {
    const size_t bufferSize = sizeof(EVENT_TRACE_PROPERTIES) + (1024 * sizeof(WCHAR));
    PEVENT_TRACE_PROPERTIES pProperties = (PEVENT_TRACE_PROPERTIES)calloc(1, bufferSize);

    if (pProperties) {
        pProperties->Wnode.BufferSize = (ULONG)bufferSize;
        pProperties->Wnode.Flags = WNODE_FLAG_TRACED_GUID;
        pProperties->LoggerNameOffset = sizeof(EVENT_TRACE_PROPERTIES);
        pProperties->LogFileNameOffset = sizeof(EVENT_TRACE_PROPERTIES) + (512 * sizeof(WCHAR));

        ControlTraceW(0, sessionName, pProperties, EVENT_TRACE_CONTROL_STOP);

        free(pProperties);
    }
}


/* call these ones
StopTraceByName(L"EventLog-Security");
StopTraceByName(L"EventLog-System");
StopTraceByName(L"EventLog-Application");
StopTraceByName(L"Eventlog-Microsoft-Windows-Sysmon-Operational");
StopTraceByName(L"EventLog-Microsoft-Windows-Windows Defender-Operational");
StopTraceByName(L"NT Kernel Logger");
StopTraceByName(L"DefenderApiLogger");
StopTraceByName(L"DefenderAuditLogger");

*/


//Needs to be run as admin for this to actually work