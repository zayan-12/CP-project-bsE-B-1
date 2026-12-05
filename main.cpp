#include <iostream>
#include <fstream>   // file handling (ifstream / ofstream)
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
