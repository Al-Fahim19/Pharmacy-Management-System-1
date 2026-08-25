#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <cstdio>
#include <algorithm>
#include <cctype>

using namespace std;


//                 MEDICINE STRUCTURE

struct Medicine
{
    int id;
    string name;
    string category;
    double price;
    int quantity;
    string expiry;
};



//                 COMMON FUNCTIONS
//         These functions are used by all members


// Convert string to lowercase
string toLowerCase(string text)
{
    transform(text.begin(), text.end(), text.begin(),
              [](unsigned char c)
              {
                  return tolower(c);
              });

    return text;
}


// Convert file line into Medicine structure
bool parseMedicine(string line, Medicine &m)
{
    string id;
    string price;
    string quantity;

    stringstream ss(line);

    if(!getline(ss, id, '|'))
        return false;

    if(!getline(ss, m.name, '|'))
        return false;

    if(!getline(ss, m.category, '|'))
        return false;

    if(!getline(ss, price, '|'))
        return false;

    if(!getline(ss, quantity, '|'))
        return false;

    if(!getline(ss, m.expiry))
        return false;

    try
    {
        m.id = stoi(id);
        m.price = stod(price);
        m.quantity = stoi(quantity);
    }
    catch(...)
    {
        return false;
    }

    return true;
}


// Write medicine data to file
void writeMedicine(ofstream &file, Medicine m)
{
    file << m.id << "|"
         << m.name << "|"
         << m.category << "|"
         << m.price << "|"
         << m.quantity << "|"
         << m.expiry << endl;
}


// Display medicine information
void displayMedicine(Medicine m)
{
    cout << "\n----------------------------------------\n";

    cout << "Medicine ID : " << m.id << endl;
    cout << "Name        : " << m.name << endl;
    cout << "Category    : " << m.category << endl;
    cout << "Price       : " << fixed << setprecision(2)
         << m.price << endl;
    cout << "Quantity    : " << m.quantity << endl;
    cout << "Expiry Date : " << m.expiry << endl;

    cout << "----------------------------------------\n";
}


// Get current date
string getCurrentDate()
{
    time_t now = time(0);

    tm *localTime = localtime(&now);

    int day = localTime->tm_mday;
    int month = localTime->tm_mon + 1;
    int year = localTime->tm_year + 1900;

    stringstream ss;

    ss << setfill('0') << setw(2) << day
       << "/"
       << setfill('0') << setw(2) << month
       << "/"
       << year;

    return ss.str();
}


// Get current month/year
string getCurrentMonthYear()
{
    time_t now = time(0);

    tm *localTime = localtime(&now);

    int month = localTime->tm_mon + 1;
    int year = localTime->tm_year + 1900;

    stringstream ss;

    ss << setfill('0') << setw(2) << month
       << "/" << year;

    return ss.str();
}



//                    MEMBER 1: FAHIM

// Features:
// 1. Admin Login System
// 2. Add New Medicine
// 3. Medicine Category Management
// 4. Search Medicine by Category
// 5. Expiry Date Checker



// FAHIM - 1. ADMIN LOGIN SYSTEM

bool login()
{
    string username;
    string password;

    cout << "\n========================================\n";
    cout << "              ADMIN LOGIN\n";
    cout << "========================================\n";

    cout << "Username: ";
    cin >> username;

    cout << "Password: ";
    cin >> password;

    if(username == "admin" && password == "1234")
    {
        cout << "\nLogin Successful!\n";
        return true;
    }

    cout << "\nInvalid Username or Password!\n";

    return false;
}



// FAHIM - 2. ADD NEW MEDICINE


void addMedicine()
{
    Medicine m;

    cout << "\n========================================\n";
    cout << "           ADD NEW MEDICINE\n";
    cout << "========================================\n";

    cout << "Medicine ID: ";
    cin >> m.id;

    // Duplicate ID Check
    ifstream checkFile("medicine.txt");

    string line;
    bool duplicate = false;

    while(getline(checkFile, line))
    {
        Medicine existing;

        if(parseMedicine(line, existing))
        {
            if(existing.id == m.id)
            {
                duplicate = true;
                break;
            }
        }
    }

    checkFile.close();

    if(duplicate)
    {
        cout << "\nThis Medicine ID already exists!\n";
        return;
    }

    cin.ignore(1000, '\n');

    cout << "Medicine Name: ";
    getline(cin, m.name);

    cout << "Category: ";
    getline(cin, m.category);

    cout << "Price: ";
    cin >> m.price;

    if(m.price < 0)
    {
        cout << "\nPrice cannot be negative!\n";
        return;
    }

    cout << "Quantity: ";
    cin >> m.quantity;

    if(m.quantity < 0)
    {
        cout << "\nQuantity cannot be negative!\n";
        return;
    }

    cin.ignore(1000, '\n');

    cout << "Expiry Date (MM/YYYY): ";
    getline(cin, m.expiry);

    ofstream file("medicine.txt", ios::app);

    if(!file)
    {
        cout << "\nError opening medicine file!\n";
        return;
    }

    writeMedicine(file, m);

    file.close();

    cout << "\nMedicine Added Successfully!\n";
}



// FAHIM - 3. MEDICINE CATEGORY MANAGEMENT


void categoryManagement()
{
    cout << "\n========================================\n";
    cout << "       MEDICINE CATEGORY MANAGEMENT\n";
    cout << "========================================\n";

    cout << "1. Tablet\n";
    cout << "2. Capsule\n";
    cout << "3. Syrup\n";
    cout << "4. Injection\n";
    cout << "5. Cream\n";
    cout << "6. Ointment\n";
    cout << "7. Drops\n";
    cout << "8. Other\n";

    cout << "\nThese categories can be used when adding medicines.\n";
}



// FAHIM - 4. SEARCH MEDICINE BY CATEGORY

void searchByCategory()
{
    string searchCategory;

    cin.ignore(1000, '\n');

    cout << "\n========================================\n";
    cout << "       SEARCH MEDICINE BY CATEGORY\n";
    cout << "========================================\n";

    cout << "Enter Category: ";
    getline(cin, searchCategory);

    searchCategory = toLowerCase(searchCategory);

    ifstream file("medicine.txt");

    if(!file)
    {
        cout << "\nMedicine file not found!\n";
        return;
    }

    string line;

    bool found = false;

    while(getline(file, line))
    {
        Medicine m;

        if(parseMedicine(line, m))
        {
            string category = toLowerCase(m.category);

            if(category == searchCategory)
            {
                displayMedicine(m);

                found = true;
            }
        }
    }

    file.close();

    if(!found)
    {
        cout << "\nNo medicine found in this category!\n";
    }
}



// FAHIM - 5. EXPIRY DATE CHECKER


int getMonthNumber(string month)
{
    transform(month.begin(), month.end(), month.begin(),
              [](unsigned char c)
              {
                  return tolower(c);
              });

    if(month == "1" || month == "01" ||
       month == "jan" || month == "january")
        return 1;

    if(month == "2" || month == "02" ||
       month == "feb" || month == "february")
        return 2;

    if(month == "3" || month == "03" ||
       month == "mar" || month == "march")
        return 3;

    if(month == "4" || month == "04" ||
       month == "apr" || month == "april")
        return 4;

    if(month == "5" || month == "05" ||
       month == "may")
        return 5;

    if(month == "6" || month == "06" ||
       month == "jun" || month == "june")
        return 6;

    if(month == "7" || month == "07" ||
       month == "jul" || month == "july")
        return 7;

    if(month == "8" || month == "08" ||
       month == "aug" || month == "august")
        return 8;

    if(month == "9" || month == "09" ||
       month == "sep" || month == "september")
        return 9;

    if(month == "10" ||
       month == "oct" || month == "october")
        return 10;

    if(month == "11" ||
       month == "nov" || month == "november")
        return 11;

    if(month == "12" ||
       month == "dec" || month == "december")
        return 12;

    return -1;
}


void checkExpiry()
{
    ifstream file("medicine.txt");

    if(!file)
    {
        cout << "\nMedicine file not found!\n";
        return;
    }

    string currentMonthInput;

    int currentYear;

    cout << "\n========================================\n";
    cout << "           EXPIRY DATE CHECKER\n";
    cout << "========================================\n";

    cout << "Enter Current Month (Number/Name): ";
    cin >> currentMonthInput;

    int currentMonth = getMonthNumber(currentMonthInput);

    if(currentMonth == -1)
    {
        cout << "\nInvalid Month!\n";
        file.close();
        return;
    }

    cout << "Enter Current Year: ";
    cin >> currentYear;

    string line;

    bool found = false;

    while(getline(file, line))
    {
        Medicine m;

        if(parseMedicine(line, m))
        {
            int slashPosition = m.expiry.find('/');

            if(slashPosition == string::npos)
            {
                cout << "\n" << m.name
                     << " ---> INVALID EXPIRY DATE\n";

                continue;
            }

            string monthPart =
                m.expiry.substr(0, slashPosition);

            string yearPart =
                m.expiry.substr(slashPosition + 1);

            int expiryMonth;
            int expiryYear;

            try
            {
                expiryMonth = stoi(monthPart);
                expiryYear = stoi(yearPart);
            }
            catch(...)
            {
                cout << "\n" << m.name
                     << " ---> INVALID EXPIRY DATE\n";

                continue;
            }

            cout << "\nMedicine: " << m.name;
            cout << "\nExpiry: " << m.expiry;

            if(expiryYear < currentYear ||
              (expiryYear == currentYear &&
               expiryMonth < currentMonth))
            {
                cout << "\nStatus: EXPIRED";
            }
            else
            {
                cout << "\nStatus: VALID";
            }

            cout << "\n";

            found = true;
        }
    }

    file.close();

    if(!found)
    {
        cout << "\nNo medicine data found!\n";
    }
}


// ============================================================
//                    MEMBER 2: ATIA
// ============================================================
// Features:
// 1. Update Medicine Information
// 2. Delete Medicine
// 3. Stock Management
// 4. Low Stock Alert
// 5. Search Medicine by Name/ID
// ============================================================


// ------------------------------------------------------------
// ATIA - 1. UPDATE MEDICINE INFORMATION
// ------------------------------------------------------------

void updateMedicine()
{
    int searchID;

    cout << "\n========================================\n";
    cout << "       UPDATE MEDICINE INFORMATION\n";
    cout << "========================================\n";

    cout << "Enter Medicine ID: ";
    cin >> searchID;

    ifstream file("medicine.txt");

    if(!file)
    {
        cout << "\nMedicine file not found!\n";
        return;
    }

    ofstream temp("temp.txt");

    string line;

    bool found = false;

    while(getline(file, line))
    {
        Medicine m;

        if(parseMedicine(line, m))
        {
            if(m.id == searchID)
            {
                found = true;

                cout << "\nCurrent Information:";
                displayMedicine(m);

                int choice;

                do
                {
                    cout << "\n========== UPDATE MENU ==========\n";
                    cout << "1. Update Name\n";
                    cout << "2. Update Category\n";
                    cout << "3. Update Price\n";
                    cout << "4. Update Quantity\n";
                    cout << "5. Update Expiry Date\n";
                    cout << "6. Save Changes\n";

                    cout << "\nEnter Choice: ";
                    cin >> choice;

                    cin.ignore(1000, '\n');

                    switch(choice)
                    {
                        case 1:
                            cout << "New Name: ";
                            getline(cin, m.name);

                            cout << "Name Updated!\n";
                            break;

                        case 2:
                            cout << "New Category: ";
                            getline(cin, m.category);

                            cout << "Category Updated!\n";
                            break;

                        case 3:
                            cout << "New Price: ";
                            cin >> m.price;

                            if(m.price < 0)
                                cout << "Invalid Price!\n";
                            else
                                cout << "Price Updated!\n";

                            break;

                        case 4:
                            cout << "New Quantity: ";
                            cin >> m.quantity;

                            if(m.quantity < 0)
                                cout << "Invalid Quantity!\n";
                            else
                                cout << "Quantity Updated!\n";

                            break;

                        case 5:
                            cout << "New Expiry Date (MM/YYYY): ";
                            getline(cin, m.expiry);

                            cout << "Expiry Updated!\n";
                            break;

                        case 6:
                            cout << "\nChanges Saved!\n";
                            break;

                        default:
                            cout << "\nInvalid Choice!\n";
                    }

                } while(choice != 6);

                writeMedicine(temp, m);
            }
            else
            {
                writeMedicine(temp, m);
            }
        }
        else
        {
            temp << line << endl;
        }
    }

    file.close();
    temp.close();

    if(found)
    {
        remove("medicine.txt");
        rename("temp.txt", "medicine.txt");

        cout << "\nMedicine Updated Successfully!\n";
    }
    else
    {
        remove("temp.txt");

        cout << "\nMedicine ID not found!\n";
    }
}


// ------------------------------------------------------------
// ATIA - 2. DELETE MEDICINE
// ------------------------------------------------------------

void deleteMedicine()
{
    int deleteID;

    cout << "\n========================================\n";
    cout << "             DELETE MEDICINE\n";
    cout << "========================================\n";

    cout << "Enter Medicine ID: ";
    cin >> deleteID;

    ifstream file("medicine.txt");

    if(!file)
    {
        cout << "\nMedicine file not found!\n";
        return;
    }

    ofstream temp("temp.txt");

    string line;

    bool found = false;
    bool deleted = false;

    while(getline(file, line))
    {
        Medicine m;

        if(parseMedicine(line, m))
        {
            if(m.id == deleteID)
            {
                found = true;

                displayMedicine(m);

                char confirm;

                cout << "Delete this medicine? (Y/N): ";
                cin >> confirm;

                if(confirm == 'Y' || confirm == 'y')
                {
                    deleted = true;
                    cout << "\nMedicine Deleted Successfully!\n";
                }
                else
                {
                    writeMedicine(temp, m);
                    cout << "\nDelete Cancelled!\n";
                }
            }
            else
            {
                writeMedicine(temp, m);
            }
        }
        else
        {
            temp << line << endl;
        }
    }

    file.close();
    temp.close();

    if(deleted)
    {
        remove("medicine.txt");
        rename("temp.txt", "medicine.txt");
    }
    else
    {
        remove("temp.txt");
    }

    if(!found)
    {
        cout << "\nMedicine ID not found!\n";
    }
}


// ------------------------------------------------------------
// ATIA - 3. STOCK MANAGEMENT
// ------------------------------------------------------------

void stockManagement()
{
    int medicineID;
    int newQuantity;

    cout << "\n========================================\n";
    cout << "           STOCK MANAGEMENT\n";
    cout << "========================================\n";

    cout << "Enter Medicine ID: ";
    cin >> medicineID;

    ifstream file("medicine.txt");

    if(!file)
    {
        cout << "\nMedicine file not found!\n";
        return;
    }

    ofstream temp("temp.txt");

    string line;

    bool found = false;

    while(getline(file, line))
    {
        Medicine m;

        if(parseMedicine(line, m))
        {
            if(m.id == medicineID)
            {
                found = true;

                cout << "\nCurrent Stock: "
                     << m.quantity << endl;

                cout << "Enter New Stock Quantity: ";
                cin >> newQuantity;

                if(newQuantity < 0)
                {
                    cout << "\nInvalid Quantity!\n";

                    writeMedicine(temp, m);
                }
                else
                {
                    m.quantity = newQuantity;

                    writeMedicine(temp, m);

                    cout << "\nStock Updated Successfully!\n";
                }
            }
            else
            {
                writeMedicine(temp, m);
            }
        }
        else
        {
            temp << line << endl;
        }
    }

    file.close();
    temp.close();

    if(found)
    {
        remove("medicine.txt");
        rename("temp.txt", "medicine.txt");
    }
    else
    {
        remove("temp.txt");

        cout << "\nMedicine ID not found!\n";
    }
}


// ------------------------------------------------------------
// ATIA - 4. LOW STOCK ALERT
// ------------------------------------------------------------

void lowStockAlert()
{
    int limit;

    cout << "\n========================================\n";
    cout << "            LOW STOCK ALERT\n";
    cout << "========================================\n";

    cout << "Enter Low Stock Limit: ";
    cin >> limit;

    if(limit < 0)
    {
        cout << "\nInvalid Limit!\n";
        return;
    }

    ifstream file("medicine.txt");

    if(!file)
    {
        cout << "\nMedicine file not found!\n";
        return;
    }

    string line;

    bool found = false;

    while(getline(file, line))
    {
        Medicine m;

        if(parseMedicine(line, m))
        {
            if(m.quantity <= limit)
            {
                cout << "\nMedicine: " << m.name;
                cout << "\nID: " << m.id;
                cout << "\nCurrent Stock: "
                     << m.quantity;

                if(m.quantity == 0)
                    cout << "\nStatus: OUT OF STOCK";
                else
                    cout << "\nStatus: LOW STOCK";

                cout << "\n----------------------------------------\n";

                found = true;
            }
        }
    }

    file.close();

    if(!found)
    {
        cout << "\nNo low stock medicine found.\n";
    }
}


// ------------------------------------------------------------
// ATIA - 5. SEARCH MEDICINE BY NAME / ID
// ------------------------------------------------------------

void searchByID()
{
    int id;

    cout << "\nEnter Medicine ID: ";
    cin >> id;

    ifstream file("medicine.txt");

    if(!file)
    {
        cout << "\nMedicine file not found!\n";
        return;
    }

    string line;

    bool found = false;

    while(getline(file, line))
    {
        Medicine m;

        if(parseMedicine(line, m))
        {
            if(m.id == id)
            {
                displayMedicine(m);

                found = true;
                break;
            }
        }
    }

    file.close();

    if(!found)
        cout << "\nMedicine not found!\n";
}


void searchByName()
{
    string name;

    cin.ignore(1000, '\n');

    cout << "\nEnter Medicine Name: ";
    getline(cin, name);

    name = toLowerCase(name);

    ifstream file("medicine.txt");

    if(!file)
    {
        cout << "\nMedicine file not found!\n";
        return;
    }

    string line;

    bool found = false;

    while(getline(file, line))
    {
        Medicine m;

        if(parseMedicine(line, m))
        {
            string medicineName =
                toLowerCase(m.name);

            if(medicineName.find(name) != string::npos)
            {
                displayMedicine(m);

                found = true;
            }
        }
    }

    file.close();

    if(!found)
        cout << "\nMedicine not found!\n";
}


void searchMedicine()
{
    int choice;

    cout << "\n========================================\n";
    cout << "          SEARCH MEDICINE\n";
    cout << "========================================\n";

    cout << "1. Search by ID\n";
    cout << "2. Search by Name\n";
    cout << "3. Back\n";

    cout << "\nEnter Choice: ";
    cin >> choice;

    switch(choice)
    {
        case 1:
            searchByID();
            break;

        case 2:
            searchByName();
            break;

        case 3:
            return;

        default:
            cout << "\nInvalid Choice!\n";
    }
}


//                    MEMBER 3: MREDUL
// Features:
// 1. Sell Medicine
// 2. Bill Generation
// 3. Sales History
// 4. Daily Sales Report
// 5. File Handling


// MREDUL - 1. SELL MEDICINE

void sellMedicine()
{
    int medicineID;
    int sellQuantity;

    cout << "\n========================================\n";
    cout << "             SELL MEDICINE\n";
    cout << "========================================\n";

    cout << "Enter Medicine ID: ";
    cin >> medicineID;

    ifstream file("medicine.txt");

    if(!file)
    {
        cout << "\nMedicine file not found!\n";
        return;
    }

    ofstream temp("temp.txt");

    string line;

    bool found = false;
    bool sold = false;

    Medicine soldMedicine;

    int quantitySold = 0;

    double totalAmount = 0;

    while(getline(file, line))
    {
        Medicine m;

        if(parseMedicine(line, m))
        {
            if(m.id == medicineID)
            {
                found = true;

                displayMedicine(m);

                cout << "Enter Quantity to Sell: ";
                cin >> sellQuantity;

                if(sellQuantity <= 0)
                {
                    cout << "\nInvalid Quantity!\n";

                    writeMedicine(temp, m);
                }
                else if(sellQuantity > m.quantity)
                {
                    cout << "\nNot Enough Stock!\n";

                    writeMedicine(temp, m);
                }
                else
                {
                    m.quantity -= sellQuantity;

                    soldMedicine = m;

                    quantitySold = sellQuantity;

                    totalAmount =
                        m.price * sellQuantity;

                    writeMedicine(temp, m);

                    sold = true;
                }
            }
            else
            {
                writeMedicine(temp, m);
            }
        }
        else
        {
            temp << line << endl;
        }
    }

    file.close();
    temp.close();

    if(found)
    {
        remove("medicine.txt");
        rename("temp.txt", "medicine.txt");
    }
    else
    {
        remove("temp.txt");

        cout << "\nMedicine not found!\n";

        return;
    }

    if(sold)
    {
        ofstream salesFile(
            "sales_history.txt",
            ios::app
        );

        if(salesFile)
        {
            salesFile << getCurrentDate() << "|"
                      << soldMedicine.id << "|"
                      << soldMedicine.name << "|"
                      << quantitySold << "|"
                      << soldMedicine.price << "|"
                      << totalAmount
                      << endl;

            salesFile.close();
        }

        cout << "\n========================================\n";
        cout << "       SALE COMPLETED SUCCESSFULLY\n";
        cout << "========================================\n";

        cout << "Medicine: "
             << soldMedicine.name << endl;

        cout << "Quantity Sold: "
             << quantitySold << endl;

        cout << "Total Amount: "
             << fixed << setprecision(2)
             << totalAmount << endl;
    }
}


// MREDUL - 2. BILL GENERATION


void generateBill()
{
    int medicineID;
    int quantity;

    cout << "\n========================================\n";
    cout << "             BILL GENERATION\n";
    cout << "========================================\n";

    cout << "Enter Medicine ID: ";
    cin >> medicineID;

    cout << "Enter Quantity: ";
    cin >> quantity;

    ifstream file("medicine.txt");

    if(!file)
    {
        cout << "\nMedicine file not found!\n";
        return;
    }

    string line;

    Medicine selectedMedicine;

    bool found = false;

    while(getline(file, line))
    {
        Medicine m;

        if(parseMedicine(line, m))
        {
            if(m.id == medicineID)
            {
                selectedMedicine = m;

                found = true;

                break;
            }
        }
    }

    file.close();

    if(!found)
    {
        cout << "\nMedicine not found!\n";
        return;
    }

    if(quantity <= 0)
    {
        cout << "\nInvalid Quantity!\n";
        return;
    }

    if(quantity > selectedMedicine.quantity)
    {
        cout << "\nNot Enough Stock!\n";

        return;
    }

    double subtotal =
        selectedMedicine.price * quantity;

    double discount = 0;

    if(subtotal >= 1000)
    {
        discount = subtotal * 0.05;
    }

    double total =
        subtotal - discount;

    cout << "\n\n";
    cout << "============================================\n";
    cout << "              MEDICINE STORE\n";
    cout << "                   BILL\n";
    cout << "============================================\n";

    cout << "Date: "
         << getCurrentDate() << endl;

    cout << "--------------------------------------------\n";

    cout << left
         << setw(8) << "ID"
         << setw(20) << "Medicine"
         << setw(10) << "Qty"
         << setw(10) << "Price"
         << endl;

    cout << "--------------------------------------------\n";

    cout << left
         << setw(8) << selectedMedicine.id
         << setw(20) << selectedMedicine.name
         << setw(10) << quantity
         << setw(10) << fixed
         << setprecision(2)
         << selectedMedicine.price
         << endl;

    cout << "--------------------------------------------\n";

    cout << "Subtotal     : "
         << fixed << setprecision(2)
         << subtotal << endl;

    cout << "Discount     : "
         << fixed << setprecision(2)
         << discount << endl;

    cout << "Total Amount : "
         << fixed << setprecision(2)
         << total << endl;

    cout << "============================================\n";
    cout << "              Thank You!\n";
    cout << "============================================\n";

    ofstream billFile(
        "bills.txt",
        ios::app
    );

    if(billFile)
    {
        billFile << "Date: "
                 << getCurrentDate() << endl;

        billFile << "Medicine ID: "
                 << selectedMedicine.id << endl;

        billFile << "Medicine Name: "
                 << selectedMedicine.name << endl;

        billFile << "Quantity: "
                 << quantity << endl;

        billFile << "Subtotal: "
                 << subtotal << endl;

        billFile << "Discount: "
                 << discount << endl;

        billFile << "Total: "
                 << total << endl;

        billFile << "----------------------------------------\n";

        billFile.close();
    }
}


// MREDUL - 3. SALES HISTORY


void salesHistory()
{
    ifstream file("sales_history.txt");

    if(!file)
    {
        cout << "\nNo Sales History Found!\n";
        return;
    }

    string line;

    cout << "\n============================================================\n";
    cout << "                    SALES HISTORY\n";
    cout << "============================================================\n";

    cout << left
         << setw(12) << "Date"
         << setw(8) << "ID"
         << setw(20) << "Medicine"
         << setw(10) << "Qty"
         << setw(10) << "Price"
         << setw(12) << "Total"
         << endl;

    cout << "------------------------------------------------------------\n";

    while(getline(file, line))
    {
        string date;
        string id;
        string name;
        string quantity;
        string price;
        string total;

        stringstream ss(line);

        getline(ss, date, '|');
        getline(ss, id, '|');
        getline(ss, name, '|');
        getline(ss, quantity, '|');
        getline(ss, price, '|');
        getline(ss, total, '|');

        cout << left
             << setw(12) << date
             << setw(8) << id
             << setw(20) << name
             << setw(10) << quantity
             << setw(10) << price
             << setw(12) << total
             << endl;
    }

    cout << "============================================================\n";

    file.close();
}



// MREDUL - 4. DAILY SALES REPORT

void dailySalesReport()
{
    string today = getCurrentDate();

    ifstream file("sales_history.txt");

    if(!file)
    {
        cout << "\nNo Sales History Found!\n";
        return;
    }

    string line;

    int totalItems = 0;

    double totalSales = 0;

    bool found = false;

    cout << "\n========================================\n";
    cout << "          DAILY SALES REPORT\n";
    cout << "========================================\n";

    cout << "Date: " << today << endl;

    cout << "----------------------------------------\n";

    while(getline(file, line))
    {
        string date;
        string id;
        string name;
        string quantity;
        string price;
        string total;

        stringstream ss(line);

        getline(ss, date, '|');
        getline(ss, id, '|');
        getline(ss, name, '|');
        getline(ss, quantity, '|');
        getline(ss, price, '|');
        getline(ss, total, '|');

        if(date == today)
        {
            found = true;

            int q = stoi(quantity);

            double t = stod(total);

            totalItems += q;

            totalSales += t;

            cout << "Medicine: "
                 << name << endl;

            cout << "Quantity: "
                 << q << endl;

            cout << "Total: "
                 << fixed << setprecision(2)
                 << t << endl;

            cout << "----------------------------------------\n";
        }
    }

    file.close();

    if(!found)
    {
        cout << "\nNo sales recorded today.\n";
    }
    else
    {
        cout << "\nTotal Items Sold: "
             << totalItems << endl;

        cout << "Total Sales: "
             << fixed << setprecision(2)
             << totalSales << endl;
    }

    cout << "========================================\n";
}



// MREDUL - 5. FILE HANDLING


void fileHandlingInfo()
{
    cout << "\n========================================\n";
    cout << "              FILE HANDLING\n";
    cout << "========================================\n";

    cout << "Medicine File       : medicine.txt\n";
    cout << "Sales History File  : sales_history.txt\n";
    cout << "Bill File           : bills.txt\n";

    cout << "\nFile Handling Operations:\n";

    cout << "1. Read Medicine Data\n";
    cout << "2. Write Medicine Data\n";
    cout << "3. Read Sales History\n";
    cout << "4. Write Sales History\n";
    cout << "5. Write Bill Data\n";

    cout << "\nAll data is stored using Text Files.\n";
}



//                    VIEW ALL MEDICINES
//                    COMMON FEATURE


void viewAllMedicines()
{
    ifstream file("medicine.txt");

    if(!file)
    {
        cout << "\nNo Medicine Data Found!\n";
        return;
    }

    string line;

    bool found = false;

    cout << "\n============================================================\n";
    cout << "                    ALL MEDICINES\n";
    cout << "============================================================\n";

    while(getline(file, line))
    {
        Medicine m;

        if(parseMedicine(line, m))
        {
            cout << "\nID       : " << m.id;
            cout << "\nName     : " << m.name;
            cout << "\nCategory : " << m.category;
            cout << "\nPrice    : " << fixed
                 << setprecision(2) << m.price;
            cout << "\nQuantity : " << m.quantity;
            cout << "\nExpiry   : " << m.expiry;

            cout << "\n----------------------------------------\n";

            found = true;
        }
    }

    file.close();

    if(!found)
    {
        cout << "\nNo medicine found!\n";
    }
}


//                    MAIN PROGRAM

int main()
{

    // ADMIN LOGIN


    if(!login())
    {
        return 0;
    }


    int choice;

    do
    {
        cout << "\n\n";
        cout << "================================================\n";
        cout << "       MEDICINE STORE MANAGEMENT SYSTEM\n";
        cout << "================================================\n";

        //                  MEMBER 1: FAHIM
        // ====================================================

        cout << "\n------------- FAHIM'S FEATURES -------------\n";

        cout << "1.  Add New Medicine\n";
        cout << "2.  Medicine Category Management\n";
        cout << "3.  Search Medicine by Category\n";
        cout << "4.  Expiry Date Checker\n";



        //                  MEMBER 2: ATIA
        // ====================================================

        cout << "\n------------- ATIA'S FEATURES --------------\n";

        cout << "5.  Update Medicine Information\n";
        cout << "6.  Delete Medicine\n";
        cout << "7.  Stock Management\n";
        cout << "8.  Low Stock Alert\n";
        cout << "9.  Search Medicine by Name/ID\n";


        //                  MEMBER 3: MREDUL


        cout << "\n------------- MREDUL'S FEATURES -------------\n";

        cout << "10. Sell Medicine\n";
        cout << "11. Bill Generation\n";
        cout << "12. Sales History\n";
        cout << "13. Daily Sales Report\n";
        cout << "14. File Handling Information\n";



        //                  COMMON FEATURE


        cout << "\n------------- OTHER ------------------------\n";

        cout << "15. View All Medicines\n";
        cout << "16. Exit\n";

        cout << "\nEnter Your Choice: ";
        cin >> choice;


        switch(choice)
        {

            // FAHIM


            case 1:
                addMedicine();
                break;

            case 2:
                categoryManagement();
                break;

            case 3:
                searchByCategory();
                break;

            case 4:
                checkExpiry();
                break;



            // ATIA
            case 5:
                updateMedicine();
                break;

            case 6:
                deleteMedicine();
                break;

            case 7:
                stockManagement();
                break;

            case 8:
                lowStockAlert();
                break;

            case 9:
                searchMedicine();
                break;



            // MREDUL

            case 10:
                sellMedicine();
                break;

            case 11:
                generateBill();
                break;

            case 12:
                salesHistory();
                break;

            case 13:
                dailySalesReport();
                break;

            case 14:
                fileHandlingInfo();
                break;


            // COMMON

            case 15:
                viewAllMedicines();
                break;

            case 16:
                cout << "\nThank You For Using Medicine Store Management System!\n";
                break;

            default:
                cout << "\nInvalid Choice! Please try again.\n";
        }

    } while(choice != 16);


    return 0;
}
