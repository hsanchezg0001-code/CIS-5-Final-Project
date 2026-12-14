# CIS 5 Final Project - Security Incident Log Analyzer

**Author:** Herberth Sanchez-Gomez

## What This Program Does
This C++ program collects three security incident records (name, severity level from 1 to 3, and initial alert count), optionally adds burst alerts to the first incident, prints a formatted summary table to the terminal, checks whether any high-severity incidents need escalation, and saves a summary report to `incident_report.txt`.

## CIS 5 Topics Used
- **Variables & Control Flow:** `if` / `else if` / `else` statements for severity labels, input validation/clamping, file checks, and escalation notices, plus `for` loops.
- **Functions:** Helper functions (`printDivider`, `getSeverityLabel`, `applyBurstAlerts`, `printIncidentTable`, `writeReportFile`) to keep `main` modular and readable.
- **Array & `std::string`:** A `SecurityIncident` `struct` with `std::string` and `int` fields stored in a fixed array `logs[NUM_INCIDENTS]` (no classes or `std::vector`).
- **Pointer & Reference:** A pointer (`totalAlertsPtr`) tracking total alerts and a reference (`alertRef`) updating an incident's alert count directly.
- **`<iostream>` & `<iomanip>`:** Console input/output (`cin`, `getline`, `cout`) and `setw` (`left` / `right`) for aligned columns.
- **Week 15 Library (`<fstream>`):** `ofstream` to write `incident_report.txt`.

## Sample Run
Paste your terminal output from running `.\final.exe` here after testing.

## Demo Video Link
*Demo video link:* Paste your Google Drive or YouTube demo video link here (make sure viewing permissions are enabled).
