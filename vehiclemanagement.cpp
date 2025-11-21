#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Base class
class Vehicle {
protected:
    string vehicleNo;
    string brand;
    string model;

public:
    Vehicle() {}
    Vehicle(string vNo, string b, string m) {
        vehicleNo = vNo;
        brand = b;
        model = m;
    }
 
    virtual void display() {
        cout << "Vehicle No : " << vehicleNo << endl;
        cout << "Brand      : " << brand << endl;
        cout << "Model      : " << model << endl;
    }

    string getVehicleNo() {
        return vehicleNo;
    }
};

// Derived class
class Car : public Vehicle {
    int seats;
public:
    Car() {}

    Car(string vNo, string b, string m, int s) 
        : Vehicle(vNo, b, m) 
    {
        seats = s;
    }

    void display() override {
        Vehicle::display();
        cout << "Seats      : " << seats << endl;
        cout << "------------------------------\n";
    }
};



// Add Vehicle
void addVehicle() {
    string no, brand, model;
    int seats;

    cout << "Enter Vehicle Number: ";
    cin >> no;
    string _tmp;
    getline(cin, _tmp); // consume newline after number
    cout << "Enter Brand: ";
    getline(cin, brand);
    cout << "Enter Model: ";
    getline(cin, model);
    // keep file tokens single-word: replace spaces with underscores
    for (size_t i = 0; i < brand.size(); ++i) if (brand[i] == ' ') brand[i] = '_';
    for (size_t i = 0; i < model.size(); ++i) if (model[i] == ' ') model[i] = '_';
    cout << "Enter No. of Seats: ";
    cin >> seats;
    getline(cin, _tmp);

    Car c(no, brand, model, seats);

    ofstream file("vehicles.txt", ios::app);
    file << no << " " << brand << " " << model << " " << seats << endl;
    file.close();

    cout << "\nVehicle added successfully!\n";
}

// Display Vehicles
void displayVehicles() {
    ifstream file("vehicles.txt");
    if (!file) {
        cout << "No record found!\n";
        return;
    }

    string no, brand, model;
    int seats;

    cout << "\n--- All Vehicles ---\n";

    while (file >> no >> brand >> model >> seats) {
        Car c(no, brand, model, seats);
        c.display();
    }
    file.close();
}

// (search feature removed)

// Delete Vehicle
void deleteVehicle() {
    string deleteNo;
    cout << "Enter Vehicle Number to Delete: ";
    cin >> deleteNo;

    ifstream file("vehicles.txt");
    ofstream temp("temp.txt");

    string no, brand, model;
    int seats;
    bool deleted = false;

    while (file >> no >> brand >> model >> seats) {
        if (no != deleteNo) {
            temp << no << " " << brand << " " << model << " " << seats << endl;
        } else {
            deleted = true;
        }
    }
    file.close();
    temp.close();

    remove("vehicles.txt");
    rename("temp.txt", "vehicles.txt");

    if (deleted)
        cout << "Vehicle deleted successfully!\n";
    else
        cout << "Vehicle not found!\n";
}

// update vehicl
void updateVehicle() {
    string updateNo;
    cout << "Enter Vehicle Number to Update: ";
    cin >> updateNo;

    ifstream file("vehicles.txt");
    if (!file) {
        cout << "No record found!\n";
        return;
    }

    ofstream temp("temp.txt");
    string no, brand, model;
    int seats;
    bool updated = false;

    while (file >> no >> brand >> model >> seats) {
        if (no == updateNo) {
            cout << "Enter new Brand: ";
            cin >> brand;
            cout << "Enter new Model: ";
            cin >> model;
            cout << "Enter new Seats: ";
            cin >> seats;

            temp << no << " " << brand << " " << model << " " << seats << endl;
            updated = true;
        } else {
            temp << no << " " << brand << " " << model << " " << seats << endl;
        }
    }

    file.close();
    temp.close();

    remove("vehicles.txt");
    rename("temp.txt", "vehicles.txt");

    if (updated)
        cout << "Vehicle updated successfully!\n";
    else
        cout << "Vehicle not found!\n";
}

// Main Menu
int main() {
    int choice;

    do {
        cout << "\n===== Vehicle Management System =====\n";
        cout << "1. Add Vehicle\n";
        cout << "2. Display All Vehicles\n";
        cout << "3. Delete Vehicle\n";
        cout << "4. Update Vehicle\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addVehicle(); break;
            case 2: displayVehicles(); break;
            case 3: deleteVehicle(); break;
            case 4: updateVehicle(); break;
            case 5: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 5);

    return 0;
}
