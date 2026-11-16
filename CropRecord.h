#ifndef CROP_RECORD_H
#define CROP_RECORD_H

struct CropRecord
{
    int id;
    char type;          // 'G' = Grain, 'V' = Vegetable, 'F' = Fruit
    char name[50];
    char mandi[50];
    double price;
    double extra;       // Grain: moisture %, Vegetable: shelf life (days), Fruit: sweetness (Brix)
    int day;
    int month;
    int year;
};

#endif