#include <iostream>
#include <fstream>  
#include <iomanip> 
using namespace std;

const int MAX_FLIGHTS = 20;                                           //H
const int LANDING_TIME = 5;                  
const int SAFETY_GAP = 3;                    
const int LOW_FUEL = 15;                     
const char FLIGHT_FILE[] = "flights.txt";    
const char SCHEDULE_FILE[] = "schedule.txt";                  //H

struct Flight                     // Z
{                                                  
    int flightNo;
    int arrival;     
    int fuel;        
    int type;        
    bool done;       
    int slot;       
    int delay;       
    bool diverted;   
};                            //Z


void showTime(int minutes, ostream &out)                       //H
{
    int h = (minutes / 60) % 24;
    int m = minutes % 60;
    if (h < 10) out << "0";
    out << h << ":";
    if (m < 10) out << "0";
    out << m;                                // FIX 2: semicolon
}                                                                  //H

int readInt(const char *prompt, int low, int high)                  //H
{
    int value;
    while (true)
    {
        cout << prompt;
        cin >> value;
        if (cin.fail())
        {
            cin.clear();                     // FIX 3: clera -> clear
            cin.ignore(1000, '\n');
            cout << "This is not a number.\n";
        }
        else if (value < low || value > high) // FIX 4: elif -> else if
            cout << "Please enter a value from " << low << " to " << high << ".\n";
        else
            return value;
    }
}                                                                    //H

int findSlot(int arrival, int runwayFreeTime, int flightType, int closeStart, int closeEnd)   //H
{
    int earliest = runwayFreeTime;
    if (flightType == 1) earliest += SAFETY_GAP;
    int slot = earliest;
    if (arrival > earliest) slot = arrival;
    if (closeEnd > closeStart && slot < closeEnd && slot + LANDING_TIME > closeStart)
        slot = closeEnd;                     // runway closed: wait until it reopens
    return slot;
}                                                           //H

bool isDuplicate(Flight *flights, int count, int number)     //Z
{
    for (int i = 0; i < count; i++)
        if ((flights + i)->flightNo == number) return true;
    return false;
}                                                             //Z

int addFlight(Flight *flights, int *count, int number, int hour, int minute,    //Z
              int fuelLeft, int flightType) {
    if (*count == MAX_FLIGHTS) return 3;
    if (number < 1 || hour < 0 || hour > 23 || minute < 0 || minute > 59 ||
        fuelLeft < 0 || (flightType != 1 && flightType != 2))
        return 1;
    if (isDuplicate(flights, *count, number)) return 2;

    Flight *f = &flights[*count];            
    f->flightNo = number;
    f->arrival = hour * 60 + minute;
    f->fuel = fuelLeft;
    f->type = flightType;
    (*count)++;
    return 0;
}                                                                           //z

int pickNextFlight(Flight *flights, int count, int runwayFreeTime, int closeStart, int closeEnd) //H
{
    int best = -1, bestSlot = 0;
    for (int i = 0; i < count; i++) 
    {
        Flight *f = flights + i;
        if (f->done) continue;
        int slot = findSlot(f->arrival, runwayFreeTime, f->type, closeStart, closeEnd);
        if (best == -1 || slot < bestSlot || (slot == bestSlot && f->type > (flights + best)->type)) 
        {
            best = i;
            bestSlot = slot;
        }
    }
    return best;
}                                                                             //H

void generateSchedule(Flight *flights, int count, int *order, int closeStart, int closeEnd)   //h
{
    int runwayFreeTime = -SAFETY_GAP;

    for (int i = 0; i < count; i++)
        flights[i].done = false;

    for (int step = 0; step < count; step++)
    {
        int idx = pickNextFlight(flights, count, runwayFreeTime, closeStart, closeEnd);
        Flight *f = &flights[idx];
        f->done = true;
        order[step] = idx;

        f->slot = findSlot(f->arrival, runwayFreeTime, f->type, closeStart, closeEnd);
        f->delay = f->slot - f->arrival;
        f->diverted = (f->delay >= f->fuel);

        if (!f->diverted)
            runwayFreeTime = f->slot + LANDING_TIME;
    }
}                                                                        //h

void updateStats(int *scheduled, int *diverted, int *totalDelay, int *maxDelay,          //R
                 int delay, bool landed) {
    if (landed) {
        (*scheduled)++;
        *totalDelay += delay;
        if (delay > *maxDelay) *maxDelay = delay;
    }
    else
        (*diverted)++;
}                                                                                     //R
    

void printSchedule(ostream &out, Flight *flights, int *order, int count, int closeStart, int closeEnd) {    //R
    int scheduled = 0, diverted = 0, totalDelay = 0, maxDelay = 0;
    int emergencies = 0, lowFuel = 0;

    out << "\n===== LANDING SCHEDULE =====\n";
    if (closeEnd > closeStart) {             
        out << "Runway closed: ";
        showTime(closeStart, out);
        out << " - ";
        showTime(closeEnd, out);
        out << "\n";
    }
    out << "\n";
    out << left << setw(8) << "Flight" << setw(11) << "Type" << setw(10) << "Request"
        << setw(10) << "Landing" << setw(7) << "Delay" << "Status\n";
    out << "-------------------------------------------------------------\n";

    for (int step = 0; step < count; step++) {
        Flight *f = &flights[order[step]];

        out << left << setw(8) << f->flightNo
            << setw(11) << (f->type == 2 ? "EMERGENCY" : "Normal");
        showTime(f->arrival, out);
        out << "     ";

        if (f->diverted) {
            out << setw(10) << "--" << setw(7) << f->delay
                << "DIVERTED (fuel only " << f->fuel << " min)\n";
        }
        else {
            showTime(f->slot, out);
            out << (f->slot >= 1440 ? "+" : " ") << "    ";   
            out << setw(7) << f->delay << "LANDED";
            if (f->fuel - f->delay < LOW_FUEL) {
                out << " - WARNING: fuel very low";
                lowFuel++;
            }
            out << "\n";
            if (f->type == 2) emergencies++;
        }
        updateStats(&scheduled, &diverted, &totalDelay, &maxDelay, f->delay, !f->diverted);
    }

    out << "\n--- SUMMARY ---\n";
    out << "Scheduled: " << scheduled << "   Diverted: " << diverted
        << "   Emergencies landed: " << emergencies << "   Low-fuel landings: " << lowFuel << "\n";
    if (scheduled > 0)
        out << "Average delay: " << fixed << setprecision(1) << (float)totalDelay / scheduled
            << " min   Longest delay: " << maxDelay << " min\n";
}                                                                        //R

        
void showFlights(Flight *flights, int count)                                // z
{
    cout << "\n" << left << setw(8) << "Flight" << setw(11) << "Type"
         << setw(10) << "Request" << "Fuel (min)\n";
    cout << "---------------------------------------------\n";
    for (int i = 0; i < count; i++) {
        Flight *f = flights + i;
        cout << left << setw(8) << f->flightNo << setw(11) << (f->type == 2 ? "EMERGENCY" : "Normal");
        showTime(f->arrival, cout);
        cout << "     " << f->fuel << "\n";
    }
}                                                                      // z

bool saveFlights(Flight *flights, int count)                                    //z
{                                                            
    ofstream out(FLIGHT_FILE);
    if (!out) return false;
    for (int i = 0; i < count; i++)
        out << flights[i].flightNo << " " << flights[i].arrival / 60 << " "
            << flights[i].arrival % 60 << " " << flights[i].fuel << " "
            << flights[i].type << "\n";
    out.close();
    return true;
}                                                                             //z

int loadFlights(Flight *flights, int *count, int *skipped)                     //z
 { 
    ifstream in(FLIGHT_FILE);
    if (!in) return -1;
    *count = 0;
    *skipped = 0;
    int number, hour, minute, fuelLeft, flightType;
    while (in >> number >> hour >> minute >> fuelLeft >> flightType)
        if (addFlight(flights, count, number, hour, minute, fuelLeft, flightType) != 0)
            (*skipped)++;
    in.close();
    return *count;
}                                                                                  //z
int main() {
    Flight flights[MAX_FLIGHTS];
    int order[MAX_FLIGHTS];
    int closeStart = 0;
    int closeEnd = 0;
    int count = 0;
    int choice = 0;

    cout << "Welcome to SkyFlow - Single Runway Scheduler\n";
    cout << "Flights can be entered in any order.\n";

    while (choice != 7) {
        cout << "\n===== SKYFLOW =====\n\n";
        cout << "1. Add flight request\n";
        cout << "2. Show flight list\n";
        cout << "3. Set runway closure (weather / maintenance)\n";
        cout << "4. Generate and show schedule\n";
        cout << "5. Save flights to file\n";
        cout << "6. Load flights from file\n";
        cout << "7. Exit\n\n";
        choice = readInt("Enter your choice: ", 1, 7);

        if (choice == 1) {                                                   //z
            cout << "\n";
            int number = readInt("Flight number (1-9999): ", 1, 9999);
            int hour = readInt("Requested landing hour (0-23): ", 0, 23);
            int minute = readInt("Requested landing minute (0-59): ", 0, 59);
            int fuelLeft = readInt("Fuel left (minutes): ", 0, 1000);
            int flightType = readInt("Type (1 = Normal, 2 = Emergency): ", 1, 2);

            int result = addFlight(flights, &count, number, hour, minute, fuelLeft, flightType);
            if (result == 0)
                cout << "\nFlight " << number << " added. Total flights: " << count << "\n";
            else if (result == 2)
                cout << "\nFlight " << number << " is already in the list.\n";
            else if (result == 3)
                cout << "\nFlight list is full.\n";
            else
                cout << "\nInvalid details. Request cancelled.\n";
        }                                                                    //z
        else if (choice == 2) {                                              //z
            if (count == 0)
                cout << "\nNo flights yet.\n";
            else
                showFlights(flights, count);
        }                                                                    //z

        else if (choice == 3) {                                            //R

            cout << "\nRunway closure (enter duration 0 to remove it)\n";
            int h = readInt("Closure start hour (0-23): ", 0, 23);
            int m = readInt("Closure start minute (0-59): ", 0, 59);
            int duration = readInt("Closed for how many minutes (0-720): ", 0, 720);
            closeStart = h * 60 + m;
            closeEnd = closeStart + duration;
            if (duration == 0)
                cout << "\nNo runway closure.\n";
            else {
                cout << "\nRunway will be closed ";
                showTime(closeStart, cout);
                cout << " - ";
                showTime(closeEnd, cout);
                cout << ".\n";
            }
        }
        
        else if (choice == 4) {
            
            if (count == 0)
                cout << "\nNo flights yet. Add some first.\n";
            else {
                generateSchedule(flights, count, order, closeStart, closeEnd);
                printSchedule(cout, flights, order, count, closeStart, closeEnd);

                if (readInt("\nSave this schedule to file? (1 = Yes, 0 = No): ", 0, 1) == 1) {
                    ofstream out(SCHEDULE_FILE);
                    printSchedule(out, flights, order, count, closeStart, closeEnd);   
                    out.close();
                    cout << "Saved to " << SCHEDULE_FILE << "\n";
                }
            }
        }                                                                    //R
        
        else if (choice == 5) {                                              //z
            if (count == 0)
                cout << "\nNothing to save yet.\n";
            else if (saveFlights(flights, count))
                cout << "\n" << count << " flights saved to " << FLIGHT_FILE << "\n";
            else
                cout << "\nCould not write " << FLIGHT_FILE << "\n";
        }                                                                    //z
        else if (choice == 6) {                                              //z
            int skipped = 0;
            int loaded = loadFlights(flights, &count, &skipped);
            if (loaded == -1)
                cout << "\nCould not open " << FLIGHT_FILE << ". Save flights first.\n";
            else
                cout << "\nLoaded " << loaded << " flights, skipped " << skipped << ".\n";
        } 
        else
            cout << "\nShutting down SkyFlow. Safe skies!\n";                                                                   //z
    }
    return 0;
}


 
