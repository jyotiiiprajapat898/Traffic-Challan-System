#include <iostream>
using namespace std;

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