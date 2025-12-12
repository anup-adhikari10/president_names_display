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

class Node {
public:
    string name;
    string party;
    Node* next;

    Node(string n, string p) : name(n), party(p), next(nullptr) {}
};

class LinkedList {
private:
    Node* head;

public:
    LinkedList() : head(nullptr) {}

    // Insert in alphabetical order
    void insert(string name, string party) {
        name = trim(name);
        party = trim(party);

        Node* newNode = new Node(name, party);

        if (!head || name < head->name) {
            newNode->next = head;
            head = newNode;
            return;
        }

        Node* curr = head;
        while (curr->next && curr->next->name < name) {
            curr = curr->next;
        }

        newNode->next = curr->next;
        curr->next = newNode;
    }

    void print() const {
        cout << "Sorted List of Presidents:\n";
        Node* curr = head;
        while (curr) {
            cout << curr->name << " (" << curr->party << ")" << endl;
            curr = curr->next;
        }
    }

    ~LinkedList() {
        Node* curr = head;
        while (curr) {
            Node* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }
    }
};

int main() {
    ifstream fin("presidents.csv"); 
    if (!fin) {
        cout << "Error opening file!" << endl;
        return 1;
    }

    LinkedList list;
    string line;

    while (getline(fin, line)) {
        stringstream ss(line);
        string name, party;
        getline(ss, name, ',');
        getline(ss, party);
        list.insert(name, party);
    }

    list.print();

    return 0;
}