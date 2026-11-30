#include "Crop.h"
#include "CropTypes.h"
#include "CropRecord.h"
#include "cropExceptions.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <cstring>
#include <limits>

using namespace std;

const char FILE_NAME[] = "crops.dat";

void clearInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Factory: allocates the right derived object with new
Crop* makeCrop(char type, const string &n, const string &m,
               double p, Date d, double extra)
{
    switch (type)
    {
        case 'G': return new Grain(n, m, p, d, extra);
        case 'V': return new Vegetable(n, m, p, d, extra);
        case 'F': return new Fruit(n, m, p, d, extra);
        default:  throw InvalidInputException("Unknown crop type code.");
    }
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

Crop* fromRecord(const CropRecord &r)
{
    Crop* c = makeCrop(r.type, r.name, r.mandi, r.price,
                       Date(r.day, r.month, r.year), r.extra);
    if (c)
        c->setID(r.id);
    return c;
}

void loadRecords(vector<Crop*> &crops)
{
    try
    {
        ifstream file(FILE_NAME, ios::binary);
        if (!file)
        {
            cout << "No existing data file found. Starting fresh.\n";
            return;
        }

        CropRecord r;
        int maxID = Crop::nextID;

        while (file.read(reinterpret_cast<char*>(&r), sizeof(r)))
        {
            // Check for duplicate IDs in file using std::find_if
            auto dup = find_if(crops.begin(), crops.end(),
                               [&r](const Crop* c) { return c->getID() == r.id; });
            if (dup != crops.end())
            {
                throw DuplicateIDException(r.id);
            }

            Crop* c = fromRecord(r);
            crops.push_back(c);

            if (r.id > maxID)
                maxID = r.id;
        }

        if (file.bad())
        {
            throw FileIOException("Read error occurred while loading crops.dat.");
        }

        Crop::nextID = maxID;
        file.close();
        cout << crops.size() << " records loaded successfully.\n";
    }
    catch (const exception &e)
    {
        cerr << "[Load Error] " << e.what() << "\n";
        throw; // Re-throw to caller
    }
}

void saveRecord(const Crop &c)
{
    try
    {
        ofstream file(FILE_NAME, ios::binary | ios::app);
        if (!file)
        {
            throw FileIOException("Unable to open file for appending.");
        }

        CropRecord r = toRecord(c);
        file.write(reinterpret_cast<const char*>(&r), sizeof(r));

        if (!file)
        {
            throw FileIOException("Failed while writing record to disk.");
        }
    }
    catch (const exception &e)
    {
        cerr << "[Save Log] " << e.what() << "\n";
        throw; // Re-throw to caller
    }
}

void rewriteFile(const vector<Crop*> &crops)
{
    try
    {
        ofstream file(FILE_NAME, ios::binary | ios::trunc);
        if (!file)
        {
            throw FileIOException("Unable to open file for rewriting.");
        }

        for (auto it = crops.begin(); it != crops.end(); ++it)
        {
            CropRecord r = toRecord(**it);
            file.write(reinterpret_cast<const char*>(&r), sizeof(r));
            if (!file)
            {
                throw FileIOException("Write failure while rewriting file.");
            }
        }
    }
    catch (const exception &e)
    {
        cerr << "[Rewrite Log] " << e.what() << "\n";
        throw; // Re-throw
    }
}

void freeAll(vector<Crop*> &crops)
{
    for (auto it = crops.begin(); it != crops.end(); ++it)
    {
        delete *it;
    }
    crops.clear();
}

void createCrop(vector<Crop*> &crops)
{
    int t;
    cout << "Type (1 = Grain, 2 = Vegetable, 3 = Fruit): ";
    if (!(cin >> t) || t < 1 || t > 3)
    {
        clearInput();
        throw InvalidInputException("Crop type must be 1, 2, or 3.");
    }
    const char codes[] = {'G', 'V', 'F'};

    string name, mandi;
    double price;
    int d, m, y;

    clearInput();

    cout << "Enter crop name: ";
    getline(cin, name);
    if (name.empty())
        throw InvalidInputException("Crop name cannot be empty.");

    cout << "Enter mandi: ";
    getline(cin, mandi);
    if (mandi.empty())
        throw InvalidInputException("Mandi name cannot be empty.");

    cout << "Enter price: ";
    if (!(cin >> price) || price < 0)
    {
        clearInput();
        throw InvalidInputException("Price must be a non-negative number.");
    }

    cout << "Enter date (dd/mm/yyyy): ";
    char s1, s2;
    if (!(cin >> d >> s1 >> m >> s2 >> y) || s1 != '/' || s2 != '/' ||
        d < 1 || d > 31 || m < 1 || m > 12 || y < 1900)
    {
        clearInput();
        throw InvalidInputException("Date must follow valid dd/mm/yyyy format.");
    }

    Crop* c = makeCrop(codes[t - 1], name, mandi, price, Date(d, m, y), 0);

    try
    {
        // Guard against duplicate IDs
        int newID = c->getID();
        auto dup = find_if(crops.begin(), crops.end(),
                           [newID](const Crop* item) { return item->getID() == newID; });
        if (dup != crops.end())
        {
            throw DuplicateIDException(newID);
        }

        double extra;
        cout << "Enter " << c->extraLabel() << ": ";
        if (!(cin >> extra) || extra < 0)
        {
            clearInput();
            throw InvalidInputException("Invalid attribute value entered.");
        }
        c->setExtra(extra);

        saveRecord(*c); // May throw and re-throw FileIOException
        crops.push_back(c);

        cout << "Crop created successfully. Assigned ID: " << c->getID() << endl;
    }
    catch (...)
    {
        // Clean up allocated memory & roll back ID on any failure, then re-throw
        delete c;
        --Crop::nextID;
        throw;
    }
}

void searchCrop(const vector<Crop*> &crops)
{
    int id;
    cout << "Enter Crop ID: ";
    if (!(cin >> id))
    {
        clearInput();
        throw InvalidInputException("Crop ID must be an integer.");
    }

    Crop* ptr = searchByID(crops, id); // Throws RecordNotFoundException if absent
    ptr->display();
}

void readFromFile(int id)
{
    try
    {
        ifstream file(FILE_NAME, ios::binary);
        if (!file)
        {
            throw FileIOException("Data file could not be opened.");
        }

        CropRecord r;
        bool found = false;

        while (file.read(reinterpret_cast<char*>(&r), sizeof(r)))
        {
            if (r.id == id)
            {
                cout << "\nRecord found in file:\n";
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
        {
            throw RecordNotFoundException(id);
        }
    }
    catch (const exception &)
    {
        throw; // Re-throw to main menu handler
    }
}

void updateInFile(const Crop &c)
{
    try
    {
        fstream file(FILE_NAME, ios::in | ios::out | ios::binary);
        if (!file)
        {
            throw FileIOException("Unable to open file for updating.");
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
                if (!file)
                {
                    throw FileIOException("Failed writing updated record to disk.");
                }
                return;
            }
        }
        throw RecordNotFoundException(c.getID());
    }
    catch (const exception &)
    {
        throw; // Re-throw
    }
}

void updateCrop(vector<Crop*> &crops)
{
    int id;
    cout << "Enter Crop ID to update: ";
    if (!(cin >> id))
    {
        clearInput();
        throw InvalidInputException("Crop ID must be an integer.");
    }

    Crop* p = searchByID(crops, id); // Throws RecordNotFoundException if absent

    cout << "\nExisting record:\n";
    p->display();

    string name, mandi;
    double price, extra;

    clearInput();

    cout << "\nEnter new crop name: ";
    getline(cin, name);
    if (name.empty())
        throw InvalidInputException("Crop name cannot be empty.");

    cout << "Enter new mandi: ";
    getline(cin, mandi);
    if (mandi.empty())
        throw InvalidInputException("Mandi name cannot be empty.");

    cout << "Enter new price: ";
    if (!(cin >> price) || price < 0)
    {
        clearInput();
        throw InvalidInputException("Price must be a non-negative number.");
    }

    cout << "Enter new " << p->extraLabel() << ": ";
    if (!(cin >> extra) || extra < 0)
    {
        clearInput();
        throw InvalidInputException("Attribute value must be non-negative.");
    }

    p->setName(name);
    p->setMandi(mandi);
    p->setPrice(price);
    p->setExtra(extra);

    updateInFile(*p);
    cout << "Record updated successfully.\n";
}

void deleteCrop(vector<Crop*> &crops)
{
    int id;
    cout << "Enter Crop ID to delete: ";
    if (!(cin >> id))
    {
        clearInput();
        throw InvalidInputException("Crop ID must be an integer.");
    }

    // Locate element using std::find_if and iterator
    auto it = find_if(crops.begin(), crops.end(),
                      [id](const Crop* c) { return c->getID() == id; });

    if (it == crops.end())
    {
        throw RecordNotFoundException(id);
    }

    delete *it;          // Free dynamically allocated object
    crops.erase(it);     // Erase iterator from vector
    rewriteFile(crops);  // Sync binary file

    cout << "Record deleted successfully.\n";
}

void compareCrops(const vector<Crop*> &crops)
{
    int id1, id2;
    cout << "Enter first Crop ID: ";
    if (!(cin >> id1))
    {
        clearInput();
        throw InvalidInputException("First Crop ID must be an integer.");
    }

    cout << "Enter second Crop ID: ";
    if (!(cin >> id2))
    {
        clearInput();
        throw InvalidInputException("Second Crop ID must be an integer.");
    }

    Crop* a = searchByID(crops, id1);
    Crop* b = searchByID(crops, id2);

    if (a->getPrice() == b->getPrice())
    {
        cout << "Both crops have the same price (" << a->getPrice() << ").\n";
    }
    else
    {
        // Using function template bestPrice<T>()
        Crop* higher = bestPrice(a, b);
        double topPrice = bestPrice(a->getPrice(), b->getPrice());

        cout << higher->getName() << " (ID " << higher->getID()
             << ") has the higher price at " << topPrice << ".\n";
    }
}

int main()
{
    vector<Crop*> crops;
    int choice = -1;

    try
    {
        loadRecords(crops);
    }
    catch (const exception &e)
    {
        cerr << "Startup warning: " << e.what() << "\n";
    }

    do
    {
        cout << "\n------ CROP MANAGEMENT SYSTEM (PHASE 3) ------\n";
        cout << "1. Create Crop\n";
        cout << "2. View All Crops\n";
        cout << "3. Search Crop by ID\n";
        cout << "4. Summary Report\n";
        cout << "5. Search Crop from File Record\n";
        cout << "6. Update Crop\n";
        cout << "7. Delete Crop\n";
        cout << "8. Compare Prices of Two Crops\n";
        cout << "9. Sort Crops\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";

        try
        {
            if (!(cin >> choice))
            {
                clearInput();
                choice = -1;
                throw InvalidInputException("Menu choice must be a number.");
            }

            switch (choice)
            {
                case 1: createCrop(crops); break;
                case 2: viewAll(crops); break;
                case 3: searchCrop(crops); break;
                case 4: summaryReport(crops); break;
                case 5:
                {
                    int id;
                    cout << "Enter Crop ID: ";
                    if (!(cin >> id))
                    {
                        clearInput();
                        throw InvalidInputException("Crop ID must be an integer.");
                    }
                    readFromFile(id);
                    break;
                }
                case 6: updateCrop(crops); break;
                case 7: deleteCrop(crops); break;
                case 8: compareCrops(crops); break;
                case 9:
                {
                    int sortOpt;
                    cout << "Sort by (1 = Price Descending, 2 = ID Ascending): ";
                    if (!(cin >> sortOpt) || (sortOpt != 1 && sortOpt != 2))
                    {
                        clearInput();
                        throw InvalidInputException("Sort option must be 1 or 2.");
                    }
                    sortCrops(crops, sortOpt == 1);
                    viewAll(crops);
                    break;
                }
                case 0: cout << "Exiting program.\n"; break;
                default: throw InvalidInputException("Menu option out of range.");
            }
        }
        catch (const CropSystemException &e)
        {
            cerr << "[Error] " << e.what() << "\n";
        }
        catch (const exception &e)
        {
            cerr << "[System Error] " << e.what() << "\n";
        }

    } while (choice != 0);

    freeAll(crops);
    return 0;
}