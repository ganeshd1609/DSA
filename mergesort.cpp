#include<iostream>
using namespace std;

class student {
public:
    string name;
    int roll;
    int marks[5];
    int total;

    void calc() {
        total = 0;

        for(int i = 0; i < 5; i++) {
            total += marks[i];
        }
    }
};

void merge(student s[], int left, int mid, int right) {

    int n1 = mid - left + 1;
    int n2 = right - mid;

    student L[n1], R[n2];

    for(int i = 0; i < n1; i++) {
        L[i] = s[left + i];
    }

    for(int j = 0; j < n2; j++) {
        R[j] = s[mid + 1 + j];
    }

    int i = 0, j = 0, k = left;

    while(i < n1 && j < n2) {

        if(L[i].total <= R[j].total) {
            s[k] = L[i];
            i++;
        }
        else {
            s[k] = R[j];
            j++;
        }

        k++;
    }

    while(i < n1) {
        s[k] = L[i];
        i++;
        k++;
    }

    while(j < n2) {
        s[k] = R[j];
        j++;
        k++;
    }
}

void mergesort(student s[], int left, int right) {

    if(left < right) {

        int mid = (left + right) / 2;

        mergesort(s, left, mid);
        mergesort(s, mid + 1, right);

        merge(s, left, mid, right);
    }
}

int main() {

    int n;

    cout << "Enter number of students: ";
    cin >> n;

    student s[n];

    for(int i = 0; i < n; i++) {

        cout << "\nEnter student details:\n";

        cout << "Name: ";
        cin >> s[i].name;

        cout << "Roll No: ";
        cin >> s[i].roll;

        cout << "Enter marks of 5 subjects:\n";

        for(int j = 0; j < 5; j++) {

            cout << "Subject " << j + 1 << ": ";
            cin >> s[i].marks[j];
        }

        s[i].calc();
    }

    mergesort(s, 0, n - 1);

    cout << "\nStudents sorted by total marks:\n";
    cout << "Name\tRoll\tTotal\n";

    for(int i = 0; i < n; i++) {

        cout << s[i].name << "\t"
             << s[i].roll << "\t"
             << s[i].total << endl;
    }

    return 0;
}