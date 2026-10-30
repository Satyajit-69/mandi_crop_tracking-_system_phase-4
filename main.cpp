#include "Crop.h"
#include "CropRecord.h"
#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;


const char FILE_NAME[] = "crops.dat";
const int MAX_CROPS = 100;



// Convert Crop object into binary record
CropRecord toRecord(const Crop &c)
{
    CropRecord r{};

    r.id = c.CropID;

    strncpy(r.name, c.name.c_str(), sizeof(r.name) - 1);
    strncpy(r.mandi, c.mandi.c_str(), sizeof(r.mandi) - 1);

    r.price = c.price;

    r.day = c.date.day;
    r.month = c.date.month;
    r.year = c.date.year;

    return r;
}

// Convert binary record into Crop object
Crop fromRecord(const CropRecord &r)
{
    Crop c;

    c.CropID = r.id;
    c.name = r.name;
    c.mandi = r.mandi;
    c.price = r.price;
    c.date = Date(r.day, r.month, r.year);

    return c;
}

// Load all records at startup
void loadRecords(Crop arr[], int &n)
{
    ifstream file(FILE_NAME, ios::binary);

    if (!file)
    {
        cout << "No existing file. Starting fresh.\n";
        return;
    }

    CropRecord r;
    int maxID = Crop::nextID;

    while (n < MAX_CROPS &&
           file.read(reinterpret_cast<char*>(&r), sizeof(r)))
    {
        arr[n++] = fromRecord(r);

        if (r.id > maxID)
            maxID = r.id;
    }

    Crop::nextID = maxID;

    file.close();

    cout << n << " records loaded successfully.\n";
}

// Append a new record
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

    file.close();
}

// Create crop
void createCrop(Crop arr[], int &n)
{
    if (n >= MAX_CROPS)
    {
        cout << "Array is full.\n";
        return;
    }

    string name, mandi;
    double price;
    int d, m, y;

    cout << "Enter crop name: ";
    cin >> name;

    cout << "Enter mandi: ";
    cin >> mandi;

    cout << "Enter price: ";
    cin >> price;

    cout << "Enter date (dd/mm/yyyy): ";
    char slash;
    cin >> d >> slash >> m >> slash >> y;

    // Parameterized constructor
    Crop temp(name, mandi, price, Date(d, m, y));

    // Copy constructor
    arr[n] = temp;

    saveRecord(arr[n]);

    cout << "Crop created. ID: " << arr[n].getID() << endl;

    n++;
}

// Search crop using array
void searchCrop(Crop arr[], int n)
{
    int id;

    cout << "Enter Crop ID: ";
    cin >> id;

    Crop* ptr = searchByID(arr, n, id);

    if (ptr != nullptr)
        ptr->display();
    else
        cout << "Crop not found.\n";
}

// Read a particular record using seekg()
void readFromFile(int id)
{
    fstream file(FILE_NAME, ios::in | ios::binary);

    if (!file)
    {
        cout << "File not found.\n";
        return;
    }

    CropRecord r;
    bool found = false;

    while (file.read(reinterpret_cast<char*>(&r), sizeof(r)))
    {
        if (r.id == id)
        {
            cout << "\nRecord found:\n";

            Crop c = fromRecord(r);
            c.display();

            found = true;
            break;
        }
    }

    if (!found)
        cout << "Record not found.\n";

    file.close();
}

// Update a particular record using seekg() and seekp()
void updateCrop(Crop arr[], int n)
{
    int id;

    cout << "Enter Crop ID to update: ";
    cin >> id;

    fstream file(FILE_NAME, ios::in | ios::out | ios::binary);

    if (!file)
    {
        cout << "File opening failed.\n";
        return;
    }

    CropRecord r;
    bool found = false;

    while (true)
    {
        streampos position = file.tellg();

        if (!file.read(reinterpret_cast<char*>(&r), sizeof(r)))
            break;

        if (r.id == id)
        {
            found = true;

            cout << "\nExisting record:\n";

            Crop oldCrop = fromRecord(r);
            oldCrop.display();

            string name, mandi;
            double price;

            cout << "\nEnter new crop name: ";
            cin >> name;

            cout << "Enter new mandi: ";
            cin >> mandi;

            cout << "Enter new price: ";
            cin >> price;

            // Preserve ID and date
            strncpy(r.name, name.c_str(), sizeof(r.name) - 1);
            r.name[sizeof(r.name) - 1] = '\0';

            strncpy(r.mandi, mandi.c_str(), sizeof(r.mandi) - 1);
            r.mandi[sizeof(r.mandi) - 1] = '\0';

            r.price = price;

            // Move output pointer to the same record
            file.clear();
            file.seekp(position);

            file.write(reinterpret_cast<const char*>(&r), sizeof(r));
            file.flush();

            // Update in-memory array too
            Crop* ptr = searchByID(arr, n, id);

            if (ptr != nullptr)
            {
                ptr->name = name;
                ptr->mandi = mandi;
                ptr->price = price;
            }

            cout << "Record updated successfully.\n";

            break;
        }
    }

    if (!found)
        cout << "Record not found.\n";

    file.close();
}

int main()
{
    Crop arr[MAX_CROPS];
    int n = 0;
    int choice;

    // Load previous records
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
        cout << "0. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                createCrop(arr, n);
                break;

            case 2:
                viewAll(arr, n);
                break;

            case 3:
                searchCrop(arr, n);
                break;

            case 4:
                summaryReport(arr, n);
                break;

            case 5:
            {
                int id;
                cout << "Enter Crop ID: ";
                cin >> id;
                readFromFile(id);
                break;
            }

            case 6:
                updateCrop(arr, n);
                break;

            case 0:
                cout << "Exiting program.\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    return 0;
}