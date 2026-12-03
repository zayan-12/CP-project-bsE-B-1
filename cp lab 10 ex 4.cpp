#include <iostream>
#include <fstream>   // file handling (ifstream / ofstream)

const int MAX_FLIGHTS = 20;                  // size of the array
const int LANDING_TIME = 5;                  // minutes a landing occupies the runway
const int SAFETY_GAP = 3;                    // extra wait for normal flights
const int LOW_FUEL = 15;                     // warning limit (minutes of fuel left)
const char FLIGHT_FILE[] = "flights.txt";    // saved flight requests
const char SCHEDULE_FILE[] = "schedule.txt"; // saved landing schedule

void showTime(int minutes, ostream &out)
{
    int h = (minutes / 60) % 24;
    int m = minutes % 60;
    if (h < 10) out <<"0";
    out << h << ":";
    if (m<10) out <<"0";
    out << m
}
int readInt (const char *promt, int low, int high)
{
    int value;
    while (true)
    {
        cout << promt;
        cin >> value;
        if (cin.fail())
        {
            cin.clera();
            cin.ignore(1000,'\n');
            cout << "this is not a number. \n ";
        }
        elif (value < low || value > high)
            cout << "pls enter value from" << low << "to" << high;
        else 
            return value;
    }
}