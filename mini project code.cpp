#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

class Patient {
public:
    int id;
    char name[50];
    char disease[50];
    int age;

    void input() {
        cout << "\nEnter ID: ";
        cin >> id;
        cout << "Enter Name: ";
        cin >> name;
        cout << "Enter Disease: ";
        cin >> disease;
        cout << "Enter Age: ";
        cin >> age;
    }

    void display() {
        cout << "\nID: " << id;
        cout << "\nName: " << name;
        cout << "\nDisease: " << disease;
        cout << "\nAge: " << age << endl;
    }
};

// Add Patient
void addPatient() {
    Patient p;
    ofstream file("hospital.dat", ios::binary | ios::app);

    p.input();
    file.write((char*)&p, sizeof(p));

    file.close();
    cout << "\nRecord Added Successfully!";
}

// Display All Patients
void displayAll() {
    Patient p;
    ifstream file("hospital.dat", ios::binary);

    cout << "\n--- Patient Records ---\n";
    while (file.read((char*)&p, sizeof(p))) {
        p.display();
    }

    file.close();
}

// Search Patient
void searchPatient() {
    Patient p;
    ifstream file("hospital.dat", ios::binary);
    int id, found = 0;

    cout << "\nEnter ID to Search: ";
    cin >> id;

    while (file.read((char*)&p, sizeof(p))) {
        if (p.id == id) {
            cout << "\nRecord Found:\n";
            p.display();
            found = 1;
            break;
        }
    }

    if (!found)
        cout << "\nRecord Not Found!";

    file.close();
}

// Delete Patient
void deletePatient() {
    Patient p;
    ifstream file("hospital.dat", ios::binary);
    ofstream temp("temp.dat", ios::binary);

    int id, found = 0;
    cout << "\nEnter ID to Delete: ";
    cin >> id;

    while (file.read((char*)&p, sizeof(p))) {
        if (p.id != id) {
            temp.write((char*)&p, sizeof(p));
        } else {
            found = 1;
        }
    }

    file.close();
    temp.close();

    remove("hospital.dat");
    rename("temp.dat", "hospital.dat");

    if (found)
        cout << "\nRecord Deleted!";
    else
        cout << "\nRecord Not Found!";
}

// Update Patient
void updatePatient() {
    Patient p;
    fstream file("hospital.dat", ios::binary | ios::in | ios::out);

    int id, found = 0;
    cout << "\nEnter ID to Update: ";
    cin >> id;

    while (file.read((char*)&p, sizeof(p))) {
        if (p.id == id) {
            cout << "\nEnter New Details:\n";
            p.input();

            int pos = -1 * sizeof(p);
            file.seekp(pos, ios::cur);
            file.write((char*)&p, sizeof(p));

            cout << "\nRecord Updated!";
            found = 1;
            break;
        }
}
 if (!found)
        cout << "\nRecord Not Found!";

    file.close();
}

int main() {
    int choice;

    do {
        cout << "\n\n===== HOSPITAL MANAGEMENT SYSTEM =====";
        cout << "\n1. Add Patient";
        cout << "\n2. Display All Patients";
        cout << "\n3. Search Patient";
        cout << "\n4. Update Patient";
        cout << "\n5. Delete Patient";
        cout << "\n6. Exit";
        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addPatient(); break;
            case 2: displayAll(); break;
            case 3: searchPatient(); break;
            case 4: updatePatient(); break;
            case 5: deletePatient(); break;
            case 6: cout << "\nExiting..."; break;
            default: cout << "\nInvalid Choice!";
        }

    } while (choice != 6);

    return 0;
}

