#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;


// Base class

class Contact {
protected:
    string name;
    string phone;
    static int totalContacts;

public:
    Contact() { totalContacts++; }
    Contact(string n, string p) : name(n), phone(p) { totalContacts++; }
    virtual ~Contact() { totalContacts--; }

    string getName() const { return name; }
    string getPhone() const { return phone; }

    virtual void display() const {
        cout << left << setw(20) << name << setw(15) << phone << endl;
    }

    void setPhone(string newPhone) { phone = newPhone; }

    static int getTotalContacts() { return totalContacts; }
};

// static member define
int Contact::totalContacts = 0;


// Derived class

class BusinessContact : public Contact {
    string company;
public:
    BusinessContact(string n, string p, string comp)
        : Contact(n, p), company(comp) {}

    void display() const override {
        cout << left << setw(20) << name
             << setw(15) << phone
             << setw(20) << company << endl;
    }

    void setCompany(string newComp) { company = newComp; }
};

// Template function for searching

template <typename T>
int findContact(const vector<T*> &contacts, const string &key) {
    for (size_t i = 0; i < contacts.size(); i++) {
        if (contacts[i]->getName() == key)
            return i;
    }
    return -1;
}


// Exception class

class FileError : public exception {
public:
    const char *what() const noexcept override {
        return "File not found or could not be opened!";
    }
};


// PhoneBook Class

class PhoneBook {
    vector<Contact*> list;

public:
    // Add new contact
    void addContact() {
        int type;
        cout << "\n1. Personal Contact\n2. Business Contact\nChoose: ";
        cin >> type;
        cin.ignore();

        string name, phone, company;
        cout << "Enter Name: ";
        getline(cin, name);
        cout << "Enter Phone: ";
        getline(cin, phone);

        if (type == 2) {
            cout << "Enter Company: ";
            getline(cin, company);
            list.push_back(new BusinessContact(name, phone, company));
        } else {
            list.push_back(new Contact(name, phone));
        }

        cout << "\nContact added successfully.\n";
    }

    // Display all contacts
    void showAll() const {
        cout << "\n---------------------------------------------\n";
        cout << left << setw(20) << "Name"
             << setw(15) << "Phone"
             << setw(20) << "Company" << endl;
        cout << "---------------------------------------------\n";
        for (auto c : list)
            c->display();
        cout << "---------------------------------------------\n";
    }

    // Search by name
    void searchContact() {
        cin.ignore();
        string key;
        cout << "Enter name to search: ";
        getline(cin, key);

        int pos = findContact(list, key);
        if (pos != -1) {
            cout << "\nContact Found:\n";
            list[pos]->display();
        } else {
            cout << "Contact not found.\n";
        }
    }

    // Delete a contact
    void deleteContact() {
        cin.ignore();
        string key;
        cout << "Enter name to delete: ";
        getline(cin, key);

        int pos = findContact(list, key);
        if (pos != -1) {
            delete list[pos];
            list.erase(list.begin() + pos);
            cout << "Contact deleted.\n";
        } else {
            cout << "Contact not found.\n";
        }
    }

    // NEW FEATURE 1: Update Contact
    void updateContact() {
        cin.ignore();
        string key;
        cout << "Enter name to update: ";
        getline(cin, key);

        int pos = findContact(list, key);
        if (pos != -1) {
            string newPhone;
            cout << "Enter new phone number: ";
            getline(cin, newPhone);
            list[pos]->setPhone(newPhone);
            cout << "Contact updated successfully.\n";
        } else {
            cout << "Contact not found.\n";
        }
    }


    // NEW FEATURE 2: Show total count
    void showTotalContacts() const {
        cout << "\nTotal Contacts in List: " << Contact::getTotalContacts() << endl;
    }

    // Save to file
    void saveToFile() {
        ofstream fout("data.txt");
        if (!fout) throw FileError();

        for (auto c : list)
            fout << c->getName() << "," << c->getPhone() << endl;

        fout.close();
        cout << "Contacts saved to file.\n";
    }

    // Load from file
    void loadFromFile() {
        ifstream fin("data.txt");
        if (!fin) throw FileError();

        string line;
        while (getline(fin, line)) {
            size_t pos = line.find(',');
            if (pos != string::npos) {
                string n = line.substr(0, pos);
                string p = line.substr(pos + 1);
                list.push_back(new Contact(n, p));
            }
        }
        fin.close();
        cout << "Contacts loaded successfully.\n";
    }

    // Destructor
    ~PhoneBook() {
        for (auto c : list)
            delete c;
        list.clear();
    }
};
int main() {
    PhoneBook pb;
    int choice;

    cout << "\n========================================";
    cout << "\n   SIMPLE PHONE BOOK MANAGEMENT SYSTEM";
    cout << "\n========================================\n";

    try {
        pb.loadFromFile();
    } catch (FileError &e) {
        cout << e.what() << endl;
    }

    while (true) {
        cout << "\n----------- MAIN MENU -----------\n";
        cout << "1. Add Contact\n";
        cout << "2. Show All Contacts\n";
        cout << "3. Search Contact\n";
        cout << "4. Delete Contact\n";
        cout << "5. Update Contact\n";
        cout << "6. Show Total Contacts\n";
        cout << "7. Save to File\n";
        cout << "8. Exit\n";
        cout << "---------------------------------\n";
        cout << "Enter choice: ";
        cin >> choice;

        try {
            switch (choice) {
            case 1: pb.addContact(); break;
            case 2: pb.showAll(); break;
            case 3: pb.searchContact(); break;
            case 4: pb.deleteContact(); break;
            case 5: pb.updateContact(); break;
            case 6: pb.showTotalContacts(); break;
            case 7: pb.saveToFile(); break;
            case 8:
                cout << "\nExiting program...\n";
                return 0;
            default:
                cout << "Invalid choice, please try again.\n";
            }
        } catch (FileError &e) {
            cout << e.what() << endl;
        } catch (...) {
            cout << "Unknown error occurred.\n";
        }
    }
}