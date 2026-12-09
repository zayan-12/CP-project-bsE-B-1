# CP-project-bsE-B-1
for cp project 
# SkyFlow - Single Runway Landing Scheduler

SkyFlow is a console program written in C++ that decides the landing order of aircraft on a single runway. It gives emergency flights priority, keeps a safety gap between normal landings, respects runway closures (weather or maintenance), and diverts any flight whose fuel would run out before it can land.

Course: Computer Programming (1st Semester, UG), Bahria University  
Report and demo deadline: 11 December 2026

## Team Members

| Member | Registration No. | GitHub Username | Main Part |
|--------|------------------|-----------------|-----------|
| Abdul Hanan Masood | 09-131262-002 | hannan1503 | Scheduling logic and program skeleton |
| Zayan Ayub | 09-131262-094 | zayan-12 | Data structure, flight list and file handling |
| Muhammad Rayan Hassan | 09-131262-066 | Rayan2007-26 | Schedule output, runway closure and report |

## Features

- Add flight requests (flight number, requested time, fuel in minutes, Normal or Emergency)
- Show the current flight list
- Set a runway closure window (weather or maintenance)
- Generate a landing schedule with delays, low-fuel warnings and diversions
- Summary of scheduled flights, diversions, average delay and longest delay
- Save and load flights (`flights.txt`) and save the schedule (`schedule.txt`)
- Input validation on every number entered

## C++ Concepts Used

Loops, conditional statements, user-defined functions, arrays, pointers, structures and file handling (bonus).

## How to Run

You need a C++ compiler such as `g++` (included with MinGW on Windows, or with `build-essential` on Linux).

1. Clone the repository: `git clone https://github.com/zayan-12/CP-project-bsE-B-1.git`
2. Open the project folder: `cd CP-project-bsE-B-1`
3. Compile: `g++ main.cpp -o skyflow`
4. Run: `./skyflow` (Linux or macOS) or `skyflow.exe` (Windows)

## Using the Program

1. Choose option 1 to add flights (up to 20).
2. Optionally choose option 3 to set a runway closure.
3. Choose option 4 to generate the landing schedule. You can then save it to `schedule.txt`.
4. Use options 5 and 6 to save your flights to `flights.txt` and load them later.
5. Choose option 7 to exit.

## Scheduling Rules

- Each landing uses the runway for 5 minutes.
- A normal flight must wait 3 minutes after the previous landing. Emergency flights do not wait for this gap.
- A flight never lands before its requested time.
- The flight that can land earliest goes next. If two can land at the same time, the emergency flight goes first.
- A landing cannot overlap a runway closure. It moves to the time the runway reopens.
- If the delay is equal to or more than the fuel left, the flight is diverted.
- If the fuel left after landing is below 15 minutes, a warning is shown.

## File Formats

`flights.txt` has one flight per line: `flightNumber hour minute fuelMinutes type` (type 1 = Normal, 2 = Emergency). Example: `103 8 3 10 2`

## Repository Contents

| File | Description |
|------|-------------|
| `main.cpp` | Complete source code |
| `README.md` | This file |
| `SkyFlow_Project_Report_Updated.docx` | Project report |
