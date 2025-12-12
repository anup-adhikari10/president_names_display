// username_final_L2.cpp
// CSIS 2610L: Final Exam Lab - L2: The Hall of Presidents
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdlib>
#include <cctype>
using namespace std;

#define MAXNUMPRES 47

struct President{
    int number;
    string fullname;
    string lastname;
    string party;
};

struct Party{
    int numMembers = 0;
    string name;
};

// Trim whitespace from both ends (helper)
static inline string trim(const string &s) {
    size_t start = 0;
    while (start < s.size() && isspace((unsigned char)s[start])) start++;
    if (start == s.size()) return "";
    size_t end = s.size() - 1;
    while (end > start && isspace((unsigned char)s[end])) end--;
    return s.substr(start, end - start + 1);
}

string getLastName(string fullname){
    // Trim first
    fullname = trim(fullname);
    if (fullname.empty()) return "";

    // Special-case Martin Van Buren: we want "Van Buren"
    // We'll check if the name contains "Van Buren" substring (case-sensitive as in file)
    if (fullname.find("Van Buren") != string::npos) {
        return "Van Buren";
    }

    // Find last whitespace -- last name is the substring after the last space
    int lastSpace = -1;
    for (int i = (int)fullname.size() - 1; i >= 0; --i) {
        if (isspace((unsigned char)fullname[i])) {
            lastSpace = i;
            break;
        }
    }
    if (lastSpace == -1) {
        // single token name
        return fullname;
    } else {
        string last = fullname.substr(lastSpace + 1);
        last = trim(last);
        // handle possible suffixes or stray punctuation (none in this dataset)
        return last;
    }
}

// Simple bubble sort on President array by lastname (ascending)
void bubbleSortByLastName(President pres[], int n) {
    if (n <= 1) return;
    bool swapped;
    for (int pass = 0; pass < n - 1; ++pass) {
        swapped = false;
        for (int i = 0; i < n - 1 - pass; ++i) {
            // compare pres[i].lastname and pres[i+1].lastname
            if (pres[i+1].lastname < pres[i].lastname) {
                // swap
                President tmp = pres[i];
                pres[i] = pres[i+1];
                pres[i+1] = tmp;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

int main(){
    President presidents[MAXNUMPRES];
    string partyNames[] = {
        "Democratic",
        "Democratic-Republican",
        "Federalist",
        "National Union",
        "Republican",
        "Unaffiliated",
        "Whig"
    };
    const int NUM_PARTYNAMES = 7;
    Party parties[10];

    // initialize parties array with names
    for (int i = 0; i < NUM_PARTYNAMES; ++i) {
        parties[i].name = partyNames[i];
        parties[i].numMembers = 0;
    }

    // Open CSV file
    ifstream infile("presidents.csv");
    if (!infile) {
        cerr << "Error opening presidents.csv" << endl;
        return 1;
    }

    string line;
    // Read and discard header line
    if (getline(infile, line)) {
        cout << "DEBUG: getline returns: " << line << endl;
        cout << "DEBUG: size of getline: " << line.size() << "\n" << endl;
        cout << "DEBUG: column header line was discarded." << endl << endl;
    }

    // Read lines
    int count = 0;
    while (getline(infile, line) && count < MAXNUMPRES) {
        cout << "DEBUG: getline returns: " << line << endl;
        cout << "DEBUG: size of getline: " << line.size() << endl;

        // Tokenize using stringstream and comma delimiter
        stringstream ss(line);
        string token;
        string tokens[3];
        int t = 0;
        while (t < 3 && getline(ss, token, ',')) {
            tokens[t++] = trim(token);
        }
        // If there are fewer than 3 tokens, try last getline without delimiter
        if (t < 3) {
            if (getline(ss, token)) tokens[t++] = trim(token);
        }

        for (int i = 0; i < t; ++i) {
            cout << "DEBUG " << i << ": token value is: " << tokens[i] << endl;
        }
        cout << endl;

        // Assign to struct
        if (t >= 3) {
            presidents[count].number = stoi(tokens[0]);
            presidents[count].fullname = tokens[1];
            presidents[count].party = tokens[2];
            // lastname will be set later using getLastName
            ++count;
        } else {
            // malformed line - skip
        }
    }
    infile.close();

    cout << endl;
    cout << "*** Checkpoint: Objective 1 complete. ***" << endl << endl;

    cout << "Number of party names: " << NUM_PARTYNAMES << endl << endl;

    // Print debug adding parties
    for (int i = 0; i < NUM_PARTYNAMES; ++i) {
        cout << "DEBUG: Adding party: " << parties[i].name << " with " << parties[i].numMembers << " members (should be 0)." << endl << endl;
    }

    // Print presidents in chronological order (as read)
    for (int i = 0; i < count; ++i) {
        cout << "***** [" << i << "] *****" << endl;
        cout << "Number:     " << presidents[i].number << endl;
        cout << "Full name:  " << presidents[i].fullname << endl;
        cout << "Party:      " << presidents[i].party << endl << endl;
    }

    // Objective 2: tally party totals
    for (int i = 0; i < count; ++i) {
        // find party index
        string pname = presidents[i].party;
        int idx = -1;
        for (int j = 0; j < NUM_PARTYNAMES; ++j) {
            if (parties[j].name == pname) { idx = j; break; }
        }
        if (idx == -1) {
            // If unknown party, add it to next available slot (not expected in this dataset)
            int next = NUM_PARTYNAMES;
            while (next < 10 && parties[next].name.size() > 0) ++next;
            if (next < 10) {
                parties[next].name = pname;
                parties[next].numMembers = 1;
            }
        } else {
            parties[idx].numMembers++;
        }
    }

    cout << "***** Party Totals: *****" << endl;
    for (int i = 0; i < NUM_PARTYNAMES; ++i) {
        cout << parties[i].name << ": " << parties[i].numMembers << endl;
    }
    cout << "*** Objective 2 complete. ***" << endl << endl;

    // Prepare getLastName for each president
    for (int i = 0; i < count; ++i) {
        presidents[i].lastname = getLastName(presidents[i].fullname);
    }

    // Sort by last name (bubble sort as required)
    // Make a copy to sort so we keep chronological array intact for comparison if needed
    President sortedPres[MAXNUMPRES];
    for (int i = 0; i < count; ++i) sortedPres[i] = presidents[i];

    bubbleSortByLastName(sortedPres, count);

    // Print sorted list in the requested format: "Lastname, number, Party"
    for (int i = 0; i < count; ++i) {
        cout << sortedPres[i].lastname << ", " << sortedPres[i].number << ", " << sortedPres[i].party << endl;
    }

    cout << endl;
    return 0;
}