// CIS 5 Final Project - Security Incident Log Analyzer
// Author: Herberth Sanchez-Gomez

#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>

using namespace std;

struct SecurityIncident {
    string title;
    int severity;
    int alertCount;
};

void printDivider(int width) {
    cout << string(width, '-') << '\n';
}

string getSeverityLabel(int severity) {
    if (severity >= 3) {
        return "HIGH";
    } else if (severity == 2) {
        return "MEDIUM";
    } else {
        return "LOW";
    }
}

void applyBurstAlerts(int& alertRef, int* totalAlertsPtr, int extraAlerts) {
    if (extraAlerts > 0) {
        alertRef += extraAlerts;
        if (totalAlertsPtr != nullptr) {
            *totalAlertsPtr += extraAlerts;
        }
    }
}

void printIncidentTable(const SecurityIncident incidents[], int size) {
    cout << "\nSECURITY INCIDENT SUMMARY\n";
    printDivider(54);
    cout << left << setw(24) << "INCIDENT"
         << left << setw(12) << "SEVERITY"
         << right << setw(8) << "SEV #"
         << right << setw(10) << "ALERTS" << '\n';
    printDivider(54);

    for (int i = 0; i < size; ++i) {
        cout << left << setw(24) << incidents[i].title
             << left << setw(12) << getSeverityLabel(incidents[i].severity)
             << right << setw(8) << incidents[i].severity
             << right << setw(10) << incidents[i].alertCount << '\n';
    }
    printDivider(54);
}

bool writeReportFile(const string& filename, const SecurityIncident incidents[], int size, int totalAlerts) {
    ofstream outFile(filename);
    if (!outFile.is_open()) {
        return false;
    }
    outFile << "Security Incident Log Report\n";
    outFile << "----------------------------\n";
    for (int i = 0; i < size; ++i) {
        outFile << (i + 1) << ". " << incidents[i].title
                << " | Severity: " << getSeverityLabel(incidents[i].severity)
                << " (" << incidents[i].severity << ")"
                << " | Alerts: " << incidents[i].alertCount << '\n';
    }
    outFile << "----------------------------\n";
    outFile << "Total Alerts Recorded: " << totalAlerts << '\n';
    outFile.close();
    return true;
}

int main() {
    const int NUM_INCIDENTS = 3;
    SecurityIncident logs[NUM_INCIDENTS];
    int totalAlerts = 0;
    int* totalAlertsPtr = &totalAlerts;

    for (int i = 0; i < NUM_INCIDENTS; ++i) {
        cout << "Incident #" << (i + 1) << " name: ";
        getline(cin >> ws, logs[i].title);

        cout << "Enter severity (1 = Low, 2 = Medium, 3 = High): ";
        cin >> logs[i].severity;
        if (logs[i].severity < 1) {
            logs[i].severity = 1;
        } else if (logs[i].severity > 3) {
            logs[i].severity = 3;
        }

        cout << "Enter initial alert count: ";
        cin >> logs[i].alertCount;
        if (logs[i].alertCount < 0) {
            logs[i].alertCount = 0;
        }

        *totalAlertsPtr += logs[i].alertCount;
        cout << '\n';
    }

    int burstAddition = 0;
    cout << "Enter extra burst alerts to add to Incident #1 (0 for none): ";
    cin >> burstAddition;
    applyBurstAlerts(logs[0].alertCount, totalAlertsPtr, burstAddition);

    printIncidentTable(logs, NUM_INCIDENTS);

    int highCount = 0;
    for (int i = 0; i < NUM_INCIDENTS; ++i) {
        if (logs[i].severity >= 3) {
            ++highCount;
        }
    }
    if (highCount > 0) {
        cout << "Action Required: " << highCount << " HIGH-severity incident(s) detected.\n";
    } else {
        cout << "Status: No HIGH-severity incidents detected.\n";
    }

    cout << "Total Alerts Across All Logs: " << *totalAlertsPtr << '\n';
    if (writeReportFile("incident_report.txt", logs, NUM_INCIDENTS, *totalAlertsPtr)) {
        cout << "Report saved to incident_report.txt\n";
    }
    return 0;
}
