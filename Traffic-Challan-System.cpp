#include <iostream>
#include <string>
#include <memory>
#include <fstream>
#include <sstream>
#include <stdexcept>
using namespace std;

class Violation {
protected:
    string vehicleNo;
    string ownerName;
    bool repeatOffender;

public:

    Violation(string vehicle, string owner, bool repeat) {
        vehicleNo = vehicle;
        ownerName = owner;
        repeatOffender = repeat;
    }

    virtual double fine() const = 0;

    virtual string getType() const = 0;

    double calculateFine() const {
        double amount = fine();

        if (repeatOffender) {
            amount *= 2;
        }

        return amount;
    }

    string getVehicleNo() const {
        return vehicleNo;
    }

    string getOwnerName() const {
        return ownerName;
    }

    bool isRepeatOffender() const {
        return repeatOffender;
    }

    virtual ~Violation() {}
};


class SignalJump : public Violation {

public:
    static int counter;

    SignalJump(string vehicle, string owner, bool repeat)
        : Violation(vehicle, owner, repeat) {
        counter++;
    }

    double fine() const override {
        return 1000;
    }

    string getType() const override {
        return "Signal Jumping";
    }
};
int SignalJump::counter = 0;

class OverSpeed : public Violation {

public:
    static int counter;

    OverSpeed(string vehicle, string owner, bool repeat)
        : Violation(vehicle, owner, repeat) {
        counter++;
    }

    double fine() const override {
        return 1500;
    }

    string getType() const override {
        return "Over Speeding";
    }
};

int OverSpeed::counter = 0;

class NoHelmet : public Violation {

public:
    static int counter;

    NoHelmet(string vehicle, string owner, bool repeat)
        : Violation(vehicle, owner, repeat) {
        counter++;
    }

    double fine() const override {
        return 500;
    }

    string getType() const override {
        return "No Helmet";
    }
};

int NoHelmet::counter = 0;

class ChallanFile {
private:
    string filename;

public:
    ChallanFile(string file) {
        filename = file;
    }

    void saveChallan(Violation* v) {

        ofstream file(filename, ios::app);

        if (!file.is_open()) {
            throw runtime_error("Unable to open challans.txt");
        }

        file << v->getVehicleNo() << "|"
             << v->getOwnerName() << "|"
             << v->getType() << "|"
             << v->calculateFine() << "|"
             << (v->isRepeatOffender() ? "Yes" : "No")
             << endl;

        if (!file.good()) {
            throw runtime_error("Error writing challan file");
        }

        file.close();
    }
};


int main() {
    ChallanFile database("challans.txt");


    int choice;

    cout << "\n========================================\n";
    cout << "   TRAFFIC VIOLATION & CHALLAN SYSTEM\n";
    cout << "========================================\n";

    do {
        cout << "\n------------- MAIN MENU -------------\n";
        cout << "1. Generate New Challan\n";
        cout << "2. Search Challan\n";
        cout << "3. Display Violation Statistics\n";
        cout << "4. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {

            
case 1: {
    string vehicle, owner;
    int type;
    bool repeat = false;

    cout << "\nEnter Vehicle Number: ";
    cin >> vehicle;

    cout << "Enter Owner Name: ";
    cin.ignore();
    getline(cin, owner);

    cout << "\nSelect Violation Type:\n";
    cout << "1. Signal Jumping\n";
    cout << "2. Over Speeding\n";
    cout << "3. No Helmet\n";
    cout << "Enter type: ";
    cin >> type;

    unique_ptr<Violation> v;

    switch (type) {
        case 1:
            v = make_unique<SignalJump>(
                vehicle, owner, repeat);
            break;

        case 2:
            v = make_unique<OverSpeed>(
                vehicle, owner, repeat);
            break;

        case 3:
            v = make_unique<NoHelmet>(
                vehicle, owner, repeat);
            break;

        default:
            cout << "\nInvalid violation type!\n";
            break;
    }

    if (v != nullptr) {
        cout << "\n========== CHALLAN DETAILS ==========\n";
        cout << "Vehicle Number : " << v->getVehicleNo() << endl;
        cout << "Owner Name     : " << v->getOwnerName() << endl;
        cout << "Violation      : " << v->getType() << endl;
        cout << "Base Fine      : Rs. " << v->fine() << endl;
        cout << "Repeat Offender: No" << endl;
        cout << "Final Fine     : Rs. "
             << v->calculateFine() << endl;

        database.saveChallan(v.get());

        cout << "\nChallan successfully generated!";
        cout << "\nSaved in challans.txt\n";
    }

    break;
}


            case 2:
                cout << "\nSearch Challan selected.\n";
                break;

            case 3:
                cout << "\nViolation Statistics selected.\n";
                break;

            case 4:
                cout << "\nThank you for using Traffic Challan System!\n";
                break;

            default:
                cout << "\nInvalid choice! Please try again.\n";
        }

    } while (choice != 4);

    return 0;
}