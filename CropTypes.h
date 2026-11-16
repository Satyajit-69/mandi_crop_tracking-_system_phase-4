#ifndef CROP_TYPES_H
#define CROP_TYPES_H

#include "Crop.h"
#include <iostream>

class Grain : public Crop
{
    double moisture;

public:
    Grain(string n, string m, double p, Date d, double mo = 0)
        : Crop(n, m, p, d), moisture(mo) {}

    const char *category() const override
    {
        return "Grain";
    }
    char typeCode() const override
    {
        return 'G';
    }
    const char *extraLabel() const override
    {
        return "moisture %";
    }
    double getExtra() const override {
        return moisture;
    }
    void setExtra(double v) override {
        moisture = v; 
    }
    void display() const override
    {
        Crop::display();
        cout << " | Grain | Moisture: " << moisture << "%\n";
    }
};

class Vegetable : public Crop
{
    double shelfLife;

public:
    Vegetable(string n, string m, double p, Date d, double s = 0)
        : Crop(n, m, p, d), shelfLife(s) {}

    const char *category() const override {
         return "Vegetable";
    }
    char typeCode() const override {
         return 'V';
    }
    const char *extraLabel() const override {
         return "shelf life (days)";
    }
    double getExtra() const override {
         return shelfLife; 
    }
    void setExtra(double v) override {
         shelfLife = v;
    }

    void display() const override
    {
        Crop::display();
        cout << " | Vegetable | Shelf life: " << shelfLife << " days\n";
    }
};

class Fruit : public Crop
{
    double sweetness;

public:
    Fruit(string n, string m, double p, Date d, double s = 0)
        : Crop(n, m, p, d), sweetness(s) {}

    const char *category() const override { return "Fruit"; }
    char typeCode() const override { return 'F'; }
    const char *extraLabel() const override { return "sweetness (Brix)"; }
    double getExtra() const override { return sweetness; }
    void setExtra(double v) override { sweetness = v; }

    void display() const override
    {
        Crop::display();
        cout << " | Fruit | Sweetness: " << sweetness << " Brix\n";
    }
};

#endif