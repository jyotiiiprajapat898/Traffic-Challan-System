#include <iostream>
#include <string>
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

int main() {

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

            case 1:
                cout << "\nGenerate New Challan selected.\n";
                break;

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