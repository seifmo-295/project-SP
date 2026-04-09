#include <iostream>
#include <string>
using namespace std;
// بسم  الله الرحمن الرحيم 

//  Constant                         
const int MAX_TECHNICIAN_COUNT = 20;
const int MAX_REQUEST_COUNT = 100;
int technicianCount = 0;
int requestCount = 0;

//  Structure
struct TestRequest {
    int requestID;
    int patientID;
    int testID;
    string requestDate;
    float resultValue;
    string status;     //  ---> Pending or Completed
    bool isAbnormal; 
};

struct LabTechnician {
    int technicianID;
    string name;
    string username;
    int password;
    int completedTestsCount;
};

//  Array of struct  
LabTechnician technicians[MAX_TECHNICIAN_COUNT];
TestRequest requests[MAX_REQUEST_COUNT];

// Functions 

// Sign Up
void techniciansignUp() {
    if (technicianCount >= MAX_TECHNICIAN_COUNT) {
        cout << "No space for more technicians!\n";
        
    }

    LabTechnician tech;
    cout << "Enter ID: ";
    cin >> tech.technicianID;
    cout << "Enter Name: ";
    cin >> tech.name;
    cout << "Enter Username: ";
    cin >> tech.username;
    cout << "Enter Password: ";
    cin >> tech.password;

    tech.completedTestsCount = 0;

    technicians[technicianCount++] = tech;

    cout << "Account created successfully!\n";
}

// Login
int technicianlogin() {
    string username;    int  password;
    cout << "Username: ";
    cin >> username;
    cout << "Password: ";
    cin >> password;

    for (int i = 0; i < technicianCount; i++) {
        if (technicians[i].username == username && technicians[i].password == password) {
            cout << " Login successful!\n";
            return i;
        }
    }

    cout << "Invalid credentials!\n";
    return -1;
}

// View Pending Requests
void viewPendingRequests() {
    cout << "\n--- Pending Requests ---\n";

    for (int i = 0; i < requestCount; i++) {
        if (requests[i].status == "Pending") 
            cout << "Request ID: " << requests[i].requestID << " | Patient ID: " << requests[i].patientID<< " | Test ID: " << requests[i].testID << endl;
        
    }
}

// Enter Test Result
void enterResult(int techIndex) {
    int id;
    cout << "Enter Request ID: ";
    cin >> id;

    for (int i = 0; i < requestCount; i++) {
        if (requests[i].requestID == id &&
            requests[i].status == "Pending") {

            cout << "Enter Result Value: ";
            cin >> requests[i].resultValue;

            
            if (requests[i].resultValue < 10 || requests[i].resultValue > 100)
                requests[i].isAbnormal = true;
            else
                requests[i].isAbnormal = false;

            requests[i].status = "Completed";

            technicians[techIndex].completedTestsCount++;

            cout << "Result entered successfully!\n";
            return;
        }
    }

    cout << "Request not found or already completed!\n";
}

// Technician Menu
void technicianMenu(int techIndex) {
    int choice;

    do {
        cout << "\n--- Technician Menu ---\n";
        cout << "1. View Pending Requests\n";
        cout << "2. Enter Test Result\n";
        cout << "3. View Completed Count\n";
        cout << "4. Logout\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                viewPendingRequests();
                break;
            case 2:
                enterResult(techIndex);
                break;
            case 3:
                cout << "Completed Tests: "
                     << technicians[techIndex].completedTestsCount << endl;
                break;
            case 4:
                cout << "Logged out.\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 4);
}

//  Main 
int main() {
    //  At least 2 lap TECHNICIAN .
technicians[0] = {1, "khaled", "khaled123", 1200, 0};
technicians[1] = {2, "omar", "omar123", 1300, 0};
technicianCount = 2;

// تعريف علي الاقل عشر طلبات اختبار 
requests[0] = {1, 101, 201, "2026-3-11", 0, "Pending", false};
requests[1] = {2, 102, 202, "2026-3-15", 0, "Pending", false};
requests[2] = {3, 103, 203, "2026-3-28", 0, "Pending", false};
requests[3] = {4, 104, 204, "2026-4-1", 0, "Pending", false};
requests[4] = {5, 105, 205, "2026-4-2", 0, "Pending", false};
requests[5] = {6, 106, 206, "2026-4-4", 0, "Pending", false};
requests[6] = {7, 107, 207, "2026-4-4", 0, "Pending", false};
requests[7] = {8, 108, 208, "2026-4-5", 0, "Pending", false};
requests[8] = {9, 109, 209, "2026-4-7", 0, "Pending", false};
requests[9] = {10, 110, 210,"2026-4-8", 0, "Pending", false};

requestCount = 10;

    int choice;

    do {
        cout << "\n--- Technician System ---\n";
        cout << "1. Login\n";
        cout << "2. Sign Up\n";
        cout << "3. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1) {
            int index = technicianlogin();
            if (index != -1) {
                technicianMenu(index);
            }
        } 
        else if (choice == 2) {
            techniciansignUp();
        }

    } while (choice != 3);

    return 0;

}