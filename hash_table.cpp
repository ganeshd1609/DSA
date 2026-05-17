#include<iostream>
using namespace std;

class Employee {
public:
    int id;
    string name;
    float salary;
    Employee* next;
};

class HashTable {
    Employee* table[10];

public:

    HashTable() {

        for(int i = 0; i < 10; i++) {
            table[i] = NULL;
        }
    }

    int hashFunction(int id) {
        return id % 10;
    }

    void insert() {

        Employee* emp = new Employee();

        cout << "Enter Employee ID: ";
        cin >> emp->id;

        cout << "Enter Name: ";
        cin >> emp->name;

        cout << "Enter Salary: ";
        cin >> emp->salary;

        emp->next = NULL;

        int index = hashFunction(emp->id);

        if(table[index] == NULL) {
            table[index] = emp;
        }
        else {

            Employee* temp = table[index];

            while(temp->next != NULL) {
                temp = temp->next;
            }

            temp->next = emp;
        }

        cout << "Employee Inserted\n";
    }

    void search() {

        int id;

        cout << "Enter Employee ID to search: ";
        cin >> id;

        int index = hashFunction(id);

        Employee* temp = table[index];

        while(temp != NULL) {

            if(temp->id == id) {

                cout << "\nEmployee Found\n";
                cout << "ID: " << temp->id << endl;
                cout << "Name: " << temp->name << endl;
                cout << "Salary: " << temp->salary << endl;

                return;
            }

            temp = temp->next;
        }

        cout << "Employee Not Found\n";
    }

    void deleteEmployee() {

        int id;

        cout << "Enter Employee ID to delete: ";
        cin >> id;

        int index = hashFunction(id);

        Employee* temp = table[index];
        Employee* prev = NULL;

        while(temp != NULL) {

            if(temp->id == id) {

                if(prev == NULL) {
                    table[index] = temp->next;
                }
                else {
                    prev->next = temp->next;
                }

                delete temp;

                cout << "Employee Deleted\n";
                return;
            }

            prev = temp;
            temp = temp->next;
        }

        cout << "Employee Not Found\n";
    }

    void display() {

        for(int i = 0; i < 10; i++) {

            cout << "\nIndex " << i << ": ";

            Employee* temp = table[i];

            while(temp != NULL) {

                cout << "[" << temp->id
                     << " " << temp->name
                     << " " << temp->salary << "] -> ";

                temp = temp->next;
            }

            cout << "NULL";
        }
    }
};

int main() {

    HashTable h;

    int choice;

    do {

        cout << "\n\n--- HASH TABLE MENU ---";
        cout << "\n1. Insert";
        cout << "\n2. Search";
        cout << "\n3. Delete";
        cout << "\n4. Display";
        cout << "\n5. Exit";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch(choice) {

            case 1:
                h.insert();
                break;

            case 2:
                h.search();
                break;

            case 3:
                h.deleteEmployee();
                break;

            case 4:
                h.display();
                break;

            case 5:
                cout << "Program Ended";
                break;

            default:
                cout << "Invalid Choice";
        }

    } while(choice != 5);

    return 0;
}