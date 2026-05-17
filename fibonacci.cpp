#include <iostream>
#include <string>
using namespace std;

int fbsearch(string arr[],int n,string key){
    int fib1=1;
    int fib2= 0;
    int fib=fib1+fib2;

    // find smallest fibonacci number >= n
    while(fib<n){
        fib2=fib1;
        fib1=fib;
        fib=fib1+fib2;
    }

    int offset=-1;

    while(fib>1){
        int i;
        if (offset + fib2 < n - 1)
            i = offset + fib2;
        else
            i = n - 1;

        if (arr[i] < key)
        {
            fib = fib1;
            fib1 = fib2;
            fib2 = fib - fib1;
            offset = i;
        }
        else if (arr[i] > key)
        {
            fib = fib2;
            fib1 = fib1 - fib2;
            fib2 = fib - fib1;
        }
        else
        {
            return i; // Book found
        }
    }

    // Check last possible position
    if (fib1 && offset + 1 < n && arr[offset + 1] == key)
        return offset + 1;

    return -1; // Book not found
}

int main(){

    string key;
    string arr[]={
        "Artificial Intelligence",
        "Computer Architecture",
        "Computer Networks",
        "Data Structures",
        "Design and Analysis of Algorithms",
        "Operating Systems",
        "Software Engineering"
    };

    int n=7;
   
    cout<<"List of books:\n";
    cout<<"Artificial Intelligence\n";
    cout<<"Computer Architecture\n";
    cout<<"Computer Networks\n";
    cout<<"Data Structures\n";
    cout<<"Design and Analysis of Algorithms\n";
    cout<<"Operating Systems\n";
    cout<<"Software Engineering\n";

    cout<<"Enter name of the book: ";
    getline(cin,key);

    int result = fbsearch(arr, n, key);

    if (result != -1)
        cout << "Hurray! Book found at position: "<< result + 1 << endl;
    else
        cout << "Book not found in the library." << endl;
   
    return 0;
}