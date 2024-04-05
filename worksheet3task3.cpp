#include <iostream>
#include <string>
#include <ctime>
using namespace std;
struct Patient {
    string dateOfVisit;
    int tokenNumber;
    bool newPatient;
    char prescribedTreatment;
    string disease;
};
struct Node {
    Patient data;
    Node* next;
};
class DepartmentQueue {
private:
    Node* nullptr;
    Node* front;
    Node* rear;
    int count;

public:
    DepartmentQueue() : front(nullptr), rear(nullptr), count(0) {}
    bool isEmpty() {
        return front == nullptr;
    }

    void enqueue(const Patient& patient) {
        Node* newNode = new Node();
        newNode->data = patient;
        newNode->next = nullptr;
        if (isEmpty()) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
        count++;
    }

    Patient dequeue() {
        if (isEmpty()) {
            cerr << "Queue underflow\n";

        }
        Node* temp = front;
        Patient patient = front->data;
        front = front->next;
        delete temp;
        count--;
        return patient;
    }

    int size() {
        return count;
    }
};
class Hospital {
private:
    DepartmentQueue* departmentQueues;
    int numDepartments;

public:
    Hospital(int numDepartments) : numDepartments(numDepartments) {
        departmentQueues = new DepartmentQueue[numDepartments];
    }

    ~Hospital() {
        delete[] departmentQueues;
    }

    void generateToken(Patient& patient) {
        patient.tokenNumber = time(0);
    }

    void registerPatient(const string& dateOfVisit, bool newPatient, char prescribedTreatment, const string& disease, int departmentIndex) {
        Patient patient;
        patient.dateOfVisit = dateOfVisit;
        generateToken(patient);
        patient.newPatient = newPatient;
        patient.prescribedTreatment = prescribedTreatment;
        patient.disease = disease;
        departmentQueues[departmentIndex].enqueue(patient);
        cout << "Patient registered successfully.\n";
    }

    int getTotalPatientsInQueue(int departmentIndex) {
        return departmentQueues[departmentIndex].size();
    }

    int getTotalWaitingPatients() {
        int totalWaitingPatients = 0;
        for (int i = 0; i < numDepartments; ++i) {
            totalWaitingPatients += departmentQueues[i].size();
        }
        return totalWaitingPatients;
    }

    double getAveragePatientsPerDay(int totalPatients, int totalDays) {
        return static_cast<double>(totalPatients) / totalDays;
    }
};

int main() {
    const int numDepartments = 2;
    Hospital hospital(numDepartments);

    int choice, departmentIndex;
    string dateOfVisit, disease;
    bool newPatient;
    char prescribedTreatment;

    cout << "\nHospital Queue Management System\n";
    cout << "1. Register a new patient\n";
    cout << "2. Total patients in a department queue\n";
    cout << "3. Total waiting patients\n";
    cout << "4. Average patients per day\n";
    cout << "5. Exit\n";
    cout << "Enter your choice: ";
    cin >> choice;

    switch (choice) {
        case 1:
            int day, month, year;
            cout << "Enter date of visit (dd/mm/yyyy): ";
            cin >> dateOfVisit;
            cout << "Is the patient new? (1 for yes, 0 for no): ";
            cin >> newPatient;
            cout << "Enter prescribed treatment (M for medication, S for surgery, etc.): ";
            cin >> prescribedTreatment;
            cout << "Enter disease: ";
            cin >> disease;
            cout << "Enter department index (0 for Pathology, 1 for Gynecology): ";
            cin >> departmentIndex;
            hospital.registerPatient(dateOfVisit, newPatient, prescribedTreatment, disease, departmentIndex);
            break;
        case 2:
            cout << "Enter department index: ";
            cin >> departmentIndex;
            cout << "Total patients in the queue: " << hospital.getTotalPatientsInQueue(departmentIndex) << endl;
            break;
        case 3:
            cout << "Total waiting patients: " << hospital.getTotalWaitingPatients() << endl;
            break;
        case 4:
            cout << "Enter total patients: ";
            int totalPatients;
            cin >> totalPatients;
            cout << "Enter total days: ";
            int totalDays;
            cin >> totalDays;
            cout << "Average patients per day: " << hospital.getAveragePatientsPerDay(totalPatients, totalDays) << endl;
            break;
        case 5:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice. Please try again.\n";
    }

    return 0;
}
