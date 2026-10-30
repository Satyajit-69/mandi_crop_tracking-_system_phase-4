#ifndef CROP_RECORD_H
#define CROP_RECORD_H

struct CropRecord
{
    int id;
    char name[50];
    char mandi[50];
    double price;
    int day;
    int month;
    int year;
};

#endif