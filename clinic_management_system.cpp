#include <iostream>
#include <string>
using namespace std;

// ---------- Linked List for Patients (Features 1-5) ----------

class PatientNode {
public:
    int id;
    string name;
    int age;
    PatientNode* next;

    PatientNode(int patientId, string patientName, int patientAge) {
        id = patientId;
        name = patientName;
        age = patientAge;
        next = nullptr;
    }
};

class PatientList {
private:
    PatientNode* head;

    PatientNode* findNode(int id);
    void printOne(PatientNode* node);

public:
    PatientList();
    ~PatientList();
    bool isEmpty();
    bool exists(int id);
    bool addPatient(int id, string name, int age);
    bool deletePatient(int id);
    bool printById(int id);
    void displayAll();
    void showStatistics();
};

PatientList::PatientList() {
    head = nullptr;
}

PatientList::~PatientList() {
    PatientNode* current = head;
    while (current != nullptr) {
        PatientNode* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    head = nullptr;
}

bool PatientList::isEmpty() {
    return head == nullptr;
}

PatientNode* PatientList::findNode(int id) {
    PatientNode* current = head;
    while (current != nullptr) {
        if (current->id == id) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

void PatientList::printOne(PatientNode* node) {
    cout << "ID: " << node->id
        << " | Name: " << node->name
        << " | Age: " << node->age << endl;
}

bool PatientList::exists(int id) {
    return findNode(id) != nullptr;
}

bool PatientList::addPatient(int id, string name, int age) {
    if (exists(id)) {
        return false;
    }

    PatientNode* newNode = new PatientNode(id, name, age);
    if (isEmpty()) {
        head = newNode;
        return true;
    }

    PatientNode* current = head;
    while (current->next != nullptr) {
        current = current->next;
    }
    current->next = newNode;
    return true;
}

bool PatientList::deletePatient(int id) {
    if (isEmpty()) {
        return false;
    }

    if (head->id == id) {
        PatientNode* temp = head;
        head = head->next;
        delete temp;
        return true;
    }

    PatientNode* current = head;
    while (current->next != nullptr && current->next->id != id) {
        current = current->next;
    }

    if (current->next == nullptr) {
        return false;
    }

    PatientNode* temp = current->next;
    current->next = temp->next;
    delete temp;
    return true;
}

bool PatientList::printById(int id) {
    PatientNode* p = findNode(id);
    if (p == nullptr) {
        return false;
    }
    printOne(p);
    return true;
}

void PatientList::displayAll() {
    if (isEmpty()) {
        cout << "No patients in the list." << endl;
        return;
    }

    PatientNode* current = head;
    while (current != nullptr) {
        printOne(current);
        current = current->next;
    }
}

void PatientList::showStatistics() {
    int count = 0;
    int totalAge = 0;
    PatientNode* current = head;

    while (current != nullptr) {
        count++;
        totalAge = totalAge + current->age;
        current = current->next;
    }

    cout << "Total patients: " << count << endl;
    cout << "Total ages: " << totalAge << endl;
}

// ---------- Linked Queue for Appointments (Features 6-8) ----------

class QueueNode {
public:
    int info;
    QueueNode* next;

    QueueNode(int value) {
        info = value;
        next = nullptr;
    }
};

class AppointmentQueue {
private:
    QueueNode* front;
    QueueNode* rear;

public:
    AppointmentQueue() {
        front = nullptr;
        rear = nullptr;
    }

    ~AppointmentQueue() {
        while (!isEmpty()) {
            dequeue();
        }
    }

    bool isEmpty() {
        return front == nullptr;
    }

    void enqueue(int id) {
        QueueNode* newNode = new QueueNode(id);
        if (isEmpty()) {
            front = newNode;
            rear = newNode;
            return;
        }
        rear->next = newNode;
        rear = newNode;
    }

    int dequeue() {
        if (isEmpty()) {
            return -1;
        }
        QueueNode* temp = front;
        int id = temp->info;
        front = front->next;
        if (front == nullptr) {
            rear = nullptr;
        }
        delete temp;
        return id;
    }

    void print() {
        if (isEmpty()) {
            cout << "Appointment queue is empty." << endl;
            return;
        }
        cout << "Waiting appointments (front -> rear): ";
        QueueNode* current = front;
        while (current != nullptr) {
            cout << current->info;
            if (current->next != nullptr) {
                cout << " -> ";
            }
            current = current->next;
        }
        cout << endl;
    }
};

// ---------- Helper Function ----------

void showMenu() {
    cout << endl;
    cout << "--- Clinic Menu ---" << endl;
    cout << "1. Add a patient" << endl;
    cout << "2. Delete a patient" << endl;
    cout << "3. Search for a patient" << endl;
    cout << "4. Display all patients" << endl;
    cout << "5. Statistics" << endl;
    cout << "6. Book an appointment" << endl;
    cout << "7. Call the next patient" << endl;
    cout << "8. Show waiting appointments" << endl;
    cout << "0. Exit" << endl;
}

// ---------- Main ----------

int main() {
    PatientList patients;
    AppointmentQueue appointments;
    int choice = -1;

    while (choice != 0) {
        showMenu();
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            int id, age;
            string name;

            cout << "Enter patient ID: ";
            cin >> id;
            if (id <= 0) {
                cout << "Invalid ID. ID must be positive." << endl;
                continue;
            }

            cout << "Enter patient name (one word): ";
            cin >> name;

            cout << "Enter patient age: ";
            cin >> age;
            if (age < 0) {
                cout << "Invalid age." << endl;
                continue;
            }

            if (patients.addPatient(id, name, age)) {
                cout << "Patient added successfully." << endl;
            } else {
                cout << "Patient ID already exists." << endl;
            }
        }
        else if (choice == 2) {
            if (patients.isEmpty()) {
                cout << "No patients in the list." << endl;
            } else {
                int id;
                cout << "Enter patient ID to delete: ";
                cin >> id;

                if (patients.deletePatient(id)) {
                    cout << "Patient deleted successfully." << endl;
                } else {
                    cout << "Patient ID not found." << endl;
                }
            }
        }
        else if (choice == 3) {
            if (patients.isEmpty()) {
                cout << "No patients in the list." << endl;
            } else {
                int id;
                cout << "Enter patient ID to search: ";
                cin >> id;

                if (!patients.printById(id)) {
                    cout << "Patient ID not found." << endl;
                }
            }
        }
        else if (choice == 4) {
            patients.displayAll();
        }
        else if (choice == 5) {
            patients.showStatistics();
        }
        else if (choice == 6) {
            int id;
            cout << "Enter patient ID to book appointment: ";
            cin >> id;

            if (!patients.exists(id)) {
                cout << "Patient ID not found. Cannot book appointment." << endl;
            } else {
                appointments.enqueue(id);
                cout << "Appointment booked successfully." << endl;
            }
        }
        else if (choice == 7) {
            if (appointments.isEmpty()) {
                cout << "Appointment queue is empty." << endl;
            } else {
                int id = appointments.dequeue();
                cout << "Calling next patient (ID: " << id << "):" << endl;
                if (!patients.printById(id)) {
                    cout << "Note: Patient record was deleted from the list." << endl;
                }
            }
        }
        else if (choice == 8) {
            appointments.print();
        }
        else if (choice == 0) {
            cout << "Goodbye." << endl;
        }
        else {
            cout << "Invalid choice. Please enter a number from 0 to 8." << endl;
        }
    }

    return 0;
}