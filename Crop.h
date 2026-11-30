#ifndef CROP_H
#define CROP_H

#include <string>
#include <vector>
#include <type_traits>

using namespace std;

class Date
{
public:
    int day, month, year;

    Date() : day(0), month(0), year(0) {}
    Date(int d, int m, int y) : day(d), month(m), year(y) {}

    void display() const;
};

class Crop // abstract: has pure virtual functions
{
protected:
    int CropID;
    string name;
    string mandi;
    double price;
    Date date;

public:
    static int nextID;

    Crop();
    Crop(string n, string m, double p, Date d);
    Crop(const Crop &obj);
    virtual ~Crop(); // virtual destructor

    // Pure virtual functions: every derived class must implement them
    virtual const char *category() const = 0;
    virtual char typeCode() const = 0;
    virtual const char *extraLabel() const = 0;
    virtual double getExtra() const = 0;
    virtual void setExtra(double v) = 0;

    // Virtual with a default body; derived classes extend it
    virtual void display() const;

    // Getters
    inline int getID() const { return CropID; }
    inline string getName() const { return name; }
    inline string getMandi() const { return mandi; }
    inline double getPrice() const { return price; }
    inline Date getDate() const { return date; }

    // Setters
    void setID(int id) { CropID = id; }
    void setName(const string &n) { name = n; }
    void setMandi(const string &m) { mandi = m; }
    void setPrice(double p) { price = p; }

    // Compare crops by price
    bool operator>(const Crop &other) const;
    bool operator<(const Crop &other) const;

    friend void summaryReport(const vector<Crop*> &crops);
};

// Function template bestPrice<T>(): works with values/objects and pointers
template <typename T>
T bestPrice(T a, T b)
{
    if constexpr (std::is_pointer<T>::value)
    {
        return (*a > *b) ? a : b;
    }
    else
    {
        return (a > b) ? a : b;
    }
}

void viewAll(const vector<Crop*> &crops);
Crop* searchByID(const vector<Crop*> &crops, int id);
void summaryReport(const vector<Crop*> &crops);
void sortCrops(vector<Crop*> &crops, bool byPrice);

#endif