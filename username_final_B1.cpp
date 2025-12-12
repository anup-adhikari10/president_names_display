#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <algorithm> 
using namespace std;

// Function to trim spaces
string trim(const string& str) {
    string s = str;
    s.erase(s.begin(), find_if(s.begin(), s.end(), [](unsigned char ch) {
        return !isspace(ch);
    }));
    s.erase(find_if(s.rbegin(), s.rend(), [](unsigned char ch) {
        return !isspace(ch);
    }).base(), s.end());
    return s;
}

// Struct for dynamic linked list node
struct President {
    string name;
    string party;
    President* next;
};

// Insert in alphabetical order
void insertSorted(President*& head, const string& name, const string& party) {
    string cleanName = trim(name);
    string cleanParty = trim(party);

    President* newNode = new President{cleanName, cleanParty, nullptr};

    if (!head || cleanName < head->name) {
        newNode->next = head;
        head = newNode;
        return;
    }

    President* curr = head;
    while (curr->next && curr->next->name < cleanName) {
        curr = curr->next;
    }

    newNode->next = curr->next;
    curr->next = newNode;
}

// Print the linked list
void printList(President* head) {
    cout << "Sorted List of Presidents:\n";
    while (head) {
        cout << head->name << " (" << head->party << ")" << endl;
        head = head->next;
    }
}

void freeList(President*& head) {
    while (head) {
        President* temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {
    ifstream fin("presidents.csv");
    if (!fin) {
        cout << "Error opening file!" << endl;
        return 1;
    }

    President* head = nullptr;
    string line;

    while (getline(fin, line)) {
        stringstream ss(line);
        string name, party;
        getline(ss, name, ',');
        getline(ss, party);
        insertSorted(head, name, party); 
    }

    printList(head);
    freeList(head);

    return 0;
}