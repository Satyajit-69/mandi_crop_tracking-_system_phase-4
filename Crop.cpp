#include "Crop.h"
#include "cropExceptions.h"
#include <iostream>
#include <algorithm>
#include <numeric>

using namespace std;

int Crop::nextID = 1000;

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

void Crop::display() const
{
    cout << CropID << " | " << name << " | " << mandi << " | " << price << " | ";
    date.display();
}

bool Crop::operator>(const Crop &other) const
{
    return price > other.price;
}

bool Crop::operator<(const Crop &other) const
{
    return price < other.price;
}

void viewAll(const vector<Crop*> &crops)
{
    if (crops.empty())
    {
        cout << "No records found.\n";
        return;
    }

    cout << "\nID | Name | Mandi | Price | Date | Type | Extra\n";
    cout << "-------------------------------------------------------------\n";

    // Iterate using STL const_iterator
    for (vector<Crop*>::const_iterator it = crops.begin(); it != crops.end(); ++it)
    {
        (*it)->display(); // run-time polymorphism
    }
}

// Search using std::find_if and throws RecordNotFoundException if missing
Crop* searchByID(const vector<Crop*> &crops, int id)
{
    auto it = find_if(crops.begin(), crops.end(),
                      [id](const Crop* c) { return c->getID() == id; });

    if (it == crops.end())
    {
        throw RecordNotFoundException(id);
    }

    return *it;
}

// Sort using std::sort with iterators
void sortCrops(vector<Crop*> &crops, bool byPrice)
{
    if (crops.empty())
    {
        cout << "No records to sort.\n";
        return;
    }

    if (byPrice)
    {
        sort(crops.begin(), crops.end(),
             [](const Crop* a, const Crop* b) { return *a > *b; }); // Highest price first
        cout << "Crops sorted by price (descending).\n";
    }
    else
    {
        sort(crops.begin(), crops.end(),
             [](const Crop* a, const Crop* b) { return a->getID() < b->getID(); }); // ID ascending
        cout << "Crops sorted by ID (ascending).\n";
    }
}

void summaryReport(const vector<Crop*> &crops)
{
    cout << "Total records: " << crops.size() << endl;

    if (crops.empty())
        return;

    double total = 0.0;
    Crop* top = crops.front();

    for (auto it = crops.begin(); it != crops.end(); ++it)
    {
        total += (*it)->price;
        top = bestPrice(top, *it); // Using function template bestPrice<T>()
    }

    cout << "Average price: " << total / crops.size() << endl;
    cout << "Highest price crop: ";
    top->display();
}