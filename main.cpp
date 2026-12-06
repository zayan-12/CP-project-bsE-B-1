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

void generateSchedule(Flight *flights, int count, int *order, int closeStart, int closeEnd)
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
}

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
