#ifndef CROP_H
#define CROP_H

#include <string>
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

    // Setters (used for updates through base-class pointers)
    void setID(int id)
    {
        CropID = id;
    }
    void setName(const string &n) { 
        name = n;
    }
    void setMandi(const string &m) {
        mandi = m;
    }
    void setPrice(double p) { 
        price = p;
    }

    // Compare crops by price
    bool operator>(const Crop &other) const;

    friend void summaryReport(Crop *arr[], int n);
};

void viewAll(Crop *arr[], int n);
Crop *searchByID(Crop *arr[], int n, int id);
void summaryReport(Crop *arr[], int n);

#endif