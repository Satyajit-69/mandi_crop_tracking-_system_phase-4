#include "Crop.h"
#include "CropTypes.h"
#include "CropRecord.h"
#include <iostream>
#include <fstream>
#include <cstring>
#include <limits>

using namespace std;

const char FILE_NAME[] = "crops.dat";
const int MAX_CROPS = 100;

void clearInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Factory: allocates the right derived object with new, returns base pointer
Crop* makeCrop(char type, const string &n, const string &m,
               double p, Date d, double extra)
{
    switch (type)
    {
        case 'G': return new Grain(n, m, p, d, extra);
        case 'V': return new Vegetable(n, m, p, d, extra);
        case 'F': return new Fruit(n, m, p, d, extra);
    }
    return nullptr;
}

CropRecord toRecord(const Crop &c)
{
    CropRecord r{};

    r.id = c.getID();
    r.type = c.typeCode();

    strncpy(r.name, c.getName().c_str(), sizeof(r.name) - 1);
    strncpy(r.mandi, c.getMandi().c_str(), sizeof(r.mandi) - 1);

    r.price = c.getPrice();
    r.extra = c.getExtra();

    Date d = c.getDate();
    r.day = d.day;
    r.month = d.month;
    r.year = d.year;

    return r;
}

// Caller owns the returned object and must delete it
Crop* fromRecord(const CropRecord &r)
{
    Crop* c = makeCrop(r.type, r.name, r.mandi, r.price,
                       Date(r.day, r.month, r.year), r.extra);
    if (c)
        c->setID(r.id);
    return c;
}

void loadRecords(Crop* arr[], int &n)
{
    ifstream file(FILE_NAME, ios::binary);

    if (!file)
    {
        cout << "No existing file. Starting fresh.\n";
        return;
    }

    CropRecord r;
    int base = Crop::nextID;   // constructors bump nextID while loading
    int maxID = base;

    while (n < MAX_CROPS &&
           file.read(reinterpret_cast<char*>(&r), sizeof(r)))
    {
        Crop* c = fromRecord(r);
        if (!c)
            continue;

        arr[n++] = c;

        if (r.id > maxID)
            maxID = r.id;
    }

    // constructor uses ++nextID, so nextID holds the last ID handed out
    Crop::nextID = maxID;

    file.close();

    cout << n << " records loaded successfully.\n";
}

void saveRecord(const Crop &c)
{
    ofstream file(FILE_NAME, ios::binary | ios::app);

    if (!file)
    {
        cout << "File opening failed.\n";
        return;
    }

    CropRecord r = toRecord(c);
    file.write(reinterpret_cast<const char*>(&r), sizeof(r));
}

// Rewrite the whole file from the array (used after delete)
void rewriteFile(Crop* arr[], int n)
{
    ofstream file(FILE_NAME, ios::binary | ios::trunc);

    for (int i = 0; i < n; i++)
    {
        CropRecord r = toRecord(*arr[i]);
        file.write(reinterpret_cast<const char*>(&r), sizeof(r));
    }
}

void freeAll(Crop* arr[], int &n)
{
    for (int i = 0; i < n; i++)
    {
        delete arr[i];          // virtual destructor -> derived part cleaned too
        arr[i] = nullptr;
    }
    n = 0;
}

void createCrop(Crop* arr[], int &n)
{
    if (n >= MAX_CROPS)
    {
        cout << "Array is full.\n";
        return;
    }

    int t;
    cout << "Type (1 = Grain, 2 = Vegetable, 3 = Fruit): ";
    if (!(cin >> t) || t < 1 || t > 3)
    {
        clearInput();
        cout << "Invalid type.\n";
        return;
    }
    const char codes[] = {'G', 'V', 'F'};

    string name, mandi;
    double price;
    int d, m, y;

    clearInput();

    cout << "Enter crop name: ";
    getline(cin, name);

    cout << "Enter mandi: ";
    getline(cin, mandi);

    cout << "Enter price: ";
    if (!(cin >> price))
    {
        clearInput();
        cout << "Invalid price.\n";
        return;
    }

    cout << "Enter date (dd/mm/yyyy): ";
    char s1, s2;
    if (!(cin >> d >> s1 >> m >> s2 >> y) || s1 != '/' || s2 != '/')
    {
        clearInput();
        cout << "Invalid date.\n";
        return;
    }

    // Dynamic object, held through a base-class pointer
    Crop* c = makeCrop(codes[t - 1], name, mandi, price, Date(d, m, y), 0);

    double extra;
    cout << "Enter " << c->extraLabel() << ": ";   // virtual call
    if (!(cin >> extra))
    {
        clearInput();
        cout << "Invalid value.\n";
        delete c;
        --Crop::nextID;         // give back the unused ID
        return;
    }
    c->setExtra(extra);

    arr[n] = c;
    saveRecord(*arr[n]);

    cout << "Crop created. ID: " << arr[n]->getID() << endl;
    n++;
}

void searchCrop(Crop* arr[], int n)
{
    int id;

    cout << "Enter Crop ID: ";
    if (!(cin >> id))
    {
        clearInput();
        cout << "Invalid ID.\n";
        return;
    }

    Crop* ptr = searchByID(arr, n, id);

    if (ptr != nullptr)
        ptr->display();
    else
        cout << "Crop not found.\n";
}

void readFromFile(int id)
{
    ifstream file(FILE_NAME, ios::binary);

    if (!file)
    {
        cout << "File not found.\n";
        return;
    }

    CropRecord r;
    bool found = false;

    file.seekg(0, ios::end);
    int total = static_cast<int>(file.tellg() / sizeof(CropRecord));

    for (int i = 0; i < total; i++)
    {
        file.seekg(static_cast<streamoff>(i) * sizeof(CropRecord), ios::beg);

        if (!file.read(reinterpret_cast<char*>(&r), sizeof(r)))
            break;

        if (r.id == id)
        {
            cout << "\nRecord found:\n";

            Crop* c = fromRecord(r);
            if (c)
            {
                c->display();
                delete c;
            }

            found = true;
            break;
        }
    }

    if (!found)
        cout << "Record not found.\n";
}

// Write one updated record back to its position in the file
void updateInFile(const Crop &c)
{
    fstream file(FILE_NAME, ios::in | ios::out | ios::binary);

    if (!file)
    {
        cout << "File opening failed.\n";
        return;
    }

    CropRecord r;

    while (true)
    {
        streampos position = file.tellg();

        if (!file.read(reinterpret_cast<char*>(&r), sizeof(r)))
            break;

        if (r.id == c.getID())
        {
            CropRecord updated = toRecord(c);

            file.clear();
            file.seekp(position);
            file.write(reinterpret_cast<const char*>(&updated), sizeof(updated));
            file.flush();
            return;
        }
    }
}

// Update through a base-class pointer
void updateCrop(Crop* arr[], int n)
{
    int id;

    cout << "Enter Crop ID to update: ";
    if (!(cin >> id))
    {
        clearInput();
        cout << "Invalid ID.\n";
        return;
    }

    Crop* p = searchByID(arr, n, id);

    if (p == nullptr)
    {
        cout << "Record not found.\n";
        return;
    }

    cout << "\nExisting record:\n";
    p->display();

    string name, mandi;
    double price, extra;

    clearInput();

    cout << "\nEnter new crop name: ";
    getline(cin, name);

    cout << "Enter new mandi: ";
    getline(cin, mandi);

    cout << "Enter new price: ";
    if (!(cin >> price))
    {
        clearInput();
        cout << "Invalid price. Update cancelled.\n";
        return;
    }

    cout << "Enter new " << p->extraLabel() << ": ";
    if (!(cin >> extra))
    {
        clearInput();
        cout << "Invalid value. Update cancelled.\n";
        return;
    }

    // All input valid: apply through the base pointer
    p->setName(name);
    p->setMandi(mandi);
    p->setPrice(price);
    p->setExtra(extra);         // virtual: dispatches to Grain/Vegetable/Fruit

    updateInFile(*p);

    cout << "Record updated successfully.\n";
}

void deleteCrop(Crop* arr[], int &n)
{
    int id;

    cout << "Enter Crop ID to delete: ";
    if (!(cin >> id))
    {
        clearInput();
        cout << "Invalid ID.\n";
        return;
    }

    for (int i = 0; i < n; i++)
    {
        if (arr[i]->getID() == id)
        {
            delete arr[i];                  // free the object

            for (int j = i; j < n - 1; j++) // close the gap
                arr[j] = arr[j + 1];

            arr[--n] = nullptr;

            rewriteFile(arr, n);
            cout << "Record deleted.\n";
            return;
        }
    }

    cout << "Record not found.\n";
}

void compareCrops(Crop* arr[], int n)
{
    int id1, id2;

    cout << "Enter first Crop ID: ";
    if (!(cin >> id1)) { clearInput(); cout << "Invalid ID.\n"; return; }

    cout << "Enter second Crop ID: ";
    if (!(cin >> id2)) { clearInput(); cout << "Invalid ID.\n"; return; }

    Crop* a = searchByID(arr, n, id1);
    Crop* b = searchByID(arr, n, id2);

    if (!a || !b)
    {
        cout << "One or both crops not found.\n";
        return;
    }

    if (*a > *b)
        cout << a->getName() << " (ID " << a->getID() << ") has the higher price.\n";
    else if (*b > *a)
        cout << b->getName() << " (ID " << b->getID() << ") has the higher price.\n";
    else
        cout << "Both crops have the same price.\n";
}

int main()
{
    Crop* arr[MAX_CROPS] = {nullptr};
    int n = 0;
    int choice = -1;

    loadRecords(arr, n);

    do
    {
        cout << "\n ------ CROP MANAGEMENT SYSTEM -----\n";
        cout << "1. Create Crop\n";
        cout << "2. View All Crops\n";
        cout << "3. Search Crop by ID\n";
        cout << "4. Summary Report\n";
        cout << "5. Search Crop from Record\n";
        cout << "6. Update Crop\n";
        cout << "7. Delete Crop\n";
        cout << "8. Compare Prices of Two Crops\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";

        if (!(cin >> choice))
        {
            clearInput();
            choice = -1;
            cout << "Invalid choice.\n";
            continue;
        }

        switch (choice)
        {
            case 1: createCrop(arr, n); break;
            case 2: viewAll(arr, n); break;
            case 3: searchCrop(arr, n); break;
            case 4: summaryReport(arr, n); break;

            case 5:
            {
                int id;
                cout << "Enter Crop ID: ";
                if (!(cin >> id))
                {
                    clearInput();
                    cout << "Invalid ID.\n";
                    break;
                }
                readFromFile(id);
                break;
            }

            case 6: updateCrop(arr, n); break;
            case 7: deleteCrop(arr, n); break;
            case 8: compareCrops(arr, n); break;
            case 0: cout << "Exiting program.\n"; break;
            default: cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    freeAll(arr, n);    // no memory leaks calling destructors

    return 0;
}