#include "Crop.h"
#include <iostream>

using namespace std;

int Crop::nextID = 1000;

// consturctors 

Crop::Crop() : CropID(0), name(""), mandi(""), price(0.0), date() {}

Crop::Crop(string n, string m, double p, Date d)
    : CropID(++nextID), name(n), mandi(m), price(p), date(d) {}

Crop::Crop(const Crop &obj)
    : CropID(obj.CropID), name(obj.name), mandi(obj.mandi),
      price(obj.price), date(obj.date) {}

Crop::~Crop() {}

void Date::display() const
{
    cout << day << "/" << month << "/" << year;
}

// Base part only (no newline); derived classes append their own details
void Crop::display() const
{
    cout << CropID << " " << name << " " << mandi << " " << price << " ";
    date.display();
}

// operator overloading  relational 
bool Crop::operator>(const Crop &other) const
{
    return price > other.price;
}

void viewAll(Crop* arr[], int n)
{
    if (n == 0)
    {
        cout << "No records found.\n";
        return;
    }

    cout << "\nID | Name | Mandi | Price | Date | Type | Extra\n";

    for (int i = 0; i < n; i++)
        arr[i]->display();      // run-time polymorphism
}

// search by id 
Crop* searchByID(Crop* arr[], int n, int id)
{
    Crop** ptr = arr;

    for (int i = 0; i < n; i++, ptr++)
    {
        if ((*ptr)->getID() == id)
            return *ptr;
    }

    return nullptr;
}

void summaryReport(Crop* arr[], int n)
{
    cout << "Total records: " << n << endl;

    if (n == 0)
        return;

    double total = 0;
    Crop* top = arr[0];

    for (int i = 0; i < n; i++)
    {
        total += arr[i]->price;

        if (*arr[i] > *top)     // overloaded operator>
            top = arr[i];
    }

    cout << "Average price: " << total / n << endl;
    cout << "Highest price: ";
    top->display();
}