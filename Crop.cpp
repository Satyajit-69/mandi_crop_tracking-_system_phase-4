#include "Crop.h"
#include <iostream>

using namespace std;

int Crop::nextID = 1000;

// Default constructor
Crop::Crop()
    : CropID(0), name(""), mandi(""),
      price(0.0), date()
{
}

// Parameterized constructor
Crop::Crop(string n, string m, double p, Date d)
    : CropID(++nextID),
      name(n),
      mandi(m),
      price(p),
      date(d)
{
}

// Copy constructor
Crop::Crop(const Crop &obj)
    : CropID(obj.CropID),
      name(obj.name),
      mandi(obj.mandi),
      price(obj.price),
      date(obj.date)
{
}

// Destructor
Crop::~Crop()
{
    // No dynamic memory allocated manually.
}

void Crop::setData(string n, string m, double p, Date d)
{
    CropID = ++nextID;
    name = n;
    mandi = m;
    price = p;
    date = d;
}

void Date::display() const
{
    cout << day << "/" << month << "/" << year;
}

void Crop::display() const
{
    cout << CropID << " "
         << name << " "
         << mandi << " "
         << price << " ";

    date.display();
    cout << endl;
}

void viewAll(Crop arr[], int n)
{
    if (n == 0)
    {
        cout << "No records found.\n";
        return;
    }

    cout << "\nID | Name | Mandi | Price | Date\n";

    for (int i = 0; i < n; i++)
        arr[i].display();
}

Crop* searchByID(Crop arr[], int n, int id)
{
    Crop* ptr = arr;

    for (int i = 0; i < n; i++, ptr++)
    {
        if (ptr->CropID == id)
            return ptr;
    }

    return nullptr;
}

void summaryReport(Crop arr[], int n)
{
    double total = 0;

    for (int i = 0; i < n; i++)
        total += arr[i].price;

    cout << "Total records: " << n << endl;

    if (n > 0)
        cout << "Average price: " << total / n << endl;
}