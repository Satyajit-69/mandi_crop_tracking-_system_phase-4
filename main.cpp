#include "Crop.h"
#include "CropRecord.h"
#include <iostream>
#include <fstream>
#include <cstring>
#include <limits>

using namespace std;

const char FILE_NAME[] = "crops.dat";
const int MAX_CROPS = 100;

// Discard the rest of the current input lines
void clearInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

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
    int maxID = 0;   // start from 0, not from Crop::nextID

    while (n < MAX_CROPS &&
           file.read(reinterpret_cast<char*>(&r), sizeof(r)))
    {
        arr[n++] = fromRecord(r);

        if (r.id > maxID)
            maxID = r.id;
    }

    // nextID = the next ID to hand out
    Crop::nextID = maxID + 1;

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

    clearInput();   // remove leftover newline from the menu choice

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

    // Parameterized constructor
    Crop temp(name, mandi, price, Date(d, m, y));

    // Copy into array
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

// Read a particular record using seekg()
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

    // Jump record by record using seekg
    file.seekg(0, ios::end);
    streampos fileSize = file.tellg();
    int total = static_cast<int>(fileSize / sizeof(CropRecord));

    for (int i = 0; i < total; i++)
    {
        file.seekg(static_cast<streamoff>(i) * sizeof(CropRecord), ios::beg);

        if (!file.read(reinterpret_cast<char*>(&r), sizeof(r)))
            break;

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
    if (!(cin >> id))
    {
        clearInput();
        cout << "Invalid ID.\n";
        return;
    }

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

            clearInput();   // remove leftover newline after reading id

            cout << "\nEnter new crop name: ";
            getline(cin, name);

            cout << "Enter new mandi: ";
            getline(cin, mandi);

            cout << "Enter new price: ";
            if (!(cin >> price))
            {
                clearInput();
                cout << "Invalid price. Update cancelled.\n";
                file.close();
                return;
            }

            // Preserve ID and date; clear old bytes first
            memset(r.name, 0, sizeof(r.name));
            memset(r.mandi, 0, sizeof(r.mandi));

            strncpy(r.name, name.c_str(), sizeof(r.name) - 1);
            strncpy(r.mandi, mandi.c_str(), sizeof(r.mandi) - 1);

            r.price = price;

            // Move output pointer back to the same record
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
    int choice = -1;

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

        if (!(cin >> choice))
        {
            clearInput();
            choice = -1;
            cout << "Invalid choice.\n";
            continue;
        }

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
                if (!(cin >> id))
                {
                    clearInput();
                    cout << "Invalid ID.\n";
                    break;
                }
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