#include <iostream>
#include <fstream>
using namespace std;

class Contact
{
    string name;
    string phone;

public:

    void addContact()
    {
        ofstream file("contacts.txt", ios::app);

        cin.ignore();

        cout << "\nEnter Name: ";
        getline(cin, name);

        cout << "Enter Phone Number: ";
        getline(cin, phone);

        file << name << " " << phone << endl;

        file.close();

        cout << "\nContact Saved Successfully!" << endl;
    }

    void viewContacts()
    {
        ifstream file("contacts.txt");

        cout << "\n===== CONTACT LIST =====\n";

        while(file >> name >> phone)
        {
            cout << "Name: " << name << endl;
            cout << "Phone: " << phone << endl;
            cout << "----------------------" << endl;
        }

        file.close();
    }

    void searchContact()
    {
        ifstream file("contacts.txt");

        string searchName;
        bool found = false;

        cin.ignore();

        cout << "\nEnter Name to Search: ";
        getline(cin, searchName);

        while(file >> name >> phone)
        {
            if(name == searchName)
            {
                cout << "\nContact Found!" << endl;
                cout << "Name: " << name << endl;
                cout << "Phone: " << phone << endl;

                found = true;
            }
        }

        if(!found)
        {
            cout << "\nContact Not Found!" << endl;
        }

        file.close();
    }

    void deleteContact()
    {
        ifstream file("contacts.txt");
        ofstream temp("temp.txt");

        string deleteName;
        bool found = false;

        cin.ignore();

        cout << "\nEnter Name to Delete: ";
        getline(cin, deleteName);

        while(file >> name >> phone)
        {
            if(name != deleteName)
            {
                temp << name << " " << phone << endl;
            }
            else
            {
                found = true;
            }
        }

        file.close();
        temp.close();

        remove("contacts.txt");
        rename("temp.txt", "contacts.txt");

        if(found)
        {
            cout << "\nContact Deleted Successfully!" << endl;
        }
        else
        {
            cout << "\nContact Not Found!" << endl;
        }
    }
};

int main()
{
    Contact c;
    int choice;

    do
    {
        cout << "\n===== CONTACT MANAGEMENT SYSTEM =====" << endl;
        cout << "1. Add Contact" << endl;
        cout << "2. View Contacts" << endl;
        cout << "3. Search Contact" << endl;
        cout << "4. Delete Contact" << endl;
        cout << "5. Exit" << endl;

        cout << "Enter Your Choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                c.addContact();
                break;

            case 2:
                c.viewContacts();
                break;

            case 3:
                c.searchContact();
                break;

            case 4:
                c.deleteContact();
                break;

            case 5:
                cout << "Thank You!" << endl;
                break;

            default:
                cout << "Invalid Choice!" << endl;
        }

    } while(choice != 5);

    return 0;
}