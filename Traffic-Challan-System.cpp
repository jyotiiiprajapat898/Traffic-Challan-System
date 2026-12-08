#include <iostream>
#include <string>
#include <memory>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <limits>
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

    // Save challan in file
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

    // Check repeat offender
    bool isRepeat(string vehicleNo) {
        ifstream file(filename);
        string line;

        while (getline(file, line)) {
            stringstream ss(line);
            string savedVehicle;

            getline(ss, savedVehicle, '|');

            if (savedVehicle == vehicleNo) {
                return true;
            }
        }

        return false;
    }

    void searchChallan(string vehicleNo) {
        ifstream file(filename);

        if (!file.is_open()) {
            cout << "\nNo challan records found.\n";
            return;
        }

        string line;
        bool found = false;

        while (getline(file, line)) {
            stringstream ss(line);
            string savedVehicle, owner, type, fine, repeat;

            getline(ss, savedVehicle, '|');
            getline(ss, owner, '|');
            getline(ss, type, '|');
            getline(ss, fine, '|');
            getline(ss, repeat, '|');

            if (savedVehicle == vehicleNo) {
                found = true;

                cout << "\n------ CHALLAN DETAILS ------\n";
                cout << "Vehicle Number: " << savedVehicle << endl;
                cout << "Owner Name: " << owner << endl;
                cout << "Violation: " << type << endl;
                cout << "Fine: Rs. " << fine << endl;
                cout << "Repeat Offender: " << repeat << endl;
            }
        }

        if (!found) {
            cout << "\nNo challan found for this vehicle.\n";
        }

        file.close();
    }

    void displayStatistics() {
        ifstream file(filename);

        if (!file.is_open()) {
            cout << "\nNo challan records found.\n";
            return;
        }

        string line;

        int signalCount = 0;
        int speedCount = 0;
        int helmetCount = 0;
        int totalCount = 0;

        while (getline(file, line)) {
            stringstream ss(line);

            string vehicle, owner, type;

            getline(ss, vehicle, '|');
            getline(ss, owner, '|');
            getline(ss, type, '|');

            if (type == "Signal Jumping") {
                signalCount++;
            }
            else if (type == "Over Speeding") {
                speedCount++;
            }
            else if (type == "No Helmet") {
                helmetCount++;
            }

            totalCount++;
        }

        cout << "\n======= VIOLATION STATISTICS =======\n";
        cout << "Signal Jumping: " << signalCount << endl;
        cout << "Over Speeding: " << speedCount << endl;
        cout << "No Helmet: " << helmetCount << endl;
        cout << "Total Challans: " << totalCount << endl;

        file.close();
    }
};
int main() {
    try {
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

            if (!(cin >> choice)) {
                cout << "\nInvalid input! Please enter a number.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            switch (choice) {

                case 1: {
                    string vehicle, owner;
                    int type;

                    cout << "\nEnter Vehicle Number: ";
                    cin >> vehicle;

                    bool repeat = database.isRepeat(vehicle);

                    cout << "Enter Owner Name: ";
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    getline(cin, owner);

                    if (owner.empty()) {
                        cout << "\nOwner name cannot be empty!\n";
                        break;
                    }

                    cout << "\nSelect Violation Type:\n";
                    cout << "1. Signal Jumping\n";
                    cout << "2. Over Speeding\n";
                    cout << "3. No Helmet\n";
                    cout << "Enter type: ";

                    if (!(cin >> type) || type < 1 || type > 3) {
                        cout << "\nInvalid violation type! Select 1, 2 or 3.\n";
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        break;
                    }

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
                    }

                    if (v != nullptr) {
                        cout << "\n========== CHALLAN DETAILS ==========\n";
                        cout << "Vehicle Number : " << v->getVehicleNo() << endl;
                        cout << "Owner Name     : " << v->getOwnerName() << endl;
                        cout << "Violation      : " << v->getType() << endl;
                        cout << "Base Fine      : Rs. " << v->fine() << endl;
                        cout << "Repeat Offender: " << (repeat ? "Yes" : "No") << endl;
                        cout << "Final Fine     : Rs. " << v->calculateFine() << endl;

                        database.saveChallan(v.get());

                        cout << "\nChallan successfully generated!\n";
                    }

                    break;
                }

                case 2: {
                    string vehicle;

                    cout << "\nEnter Vehicle Number to Search: ";
                    cin >> vehicle;

                    database.searchChallan(vehicle);
                    break;
                }

                case 3:
                    database.displayStatistics();
                    break;

                case 4:
                    cout << "\nThank you for using Traffic Challan System!\n";
                    break;

                default:
                    cout << "\nInvalid choice! Please try again.\n";
            }

        } while (choice != 4);

    }
    catch (const exception& e) {
        cerr << "\nError: " << e.what() << endl;
        return 1;
    }

    return 0;
}