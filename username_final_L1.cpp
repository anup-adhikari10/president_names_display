// username_final_L1.cpp
// CSIS 2610L: Final Exam Lab - L1: Bizarro World
#include <iostream>
#include <string>
using namespace std;

string bizarro(string message){
    string upperAlphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    string lowerAlphabet = "abcdefghijklmnopqrstuvwxyz";
    string alphabet = upperAlphabet + lowerAlphabet;

    // build reversed uppercase and lowercase
    string revUpper = "";
    string revLower = "";
    for (int i = (int)upperAlphabet.size() - 1; i >= 0; --i) revUpper.push_back(upperAlphabet[i]);
    for (int i = (int)lowerAlphabet.size() - 1; i >= 0; --i) revLower.push_back(lowerAlphabet[i]);

    string reversed = revUpper + revLower;

    // DEBUG:
    cout << "\nAlphabet: " << alphabet << endl;
    cout << "\nReversed alphabet: " << reversed << endl; // should match case order of alphabet

    string bizarroMessage = "";

    // perform translation: for each char, if alphabetic, map to reverse; otherwise keep
    for (char c : message) {
        if (c >= 'A' && c <= 'Z') {
            // uppercase: index 0..25
            int idx = c - 'A';
            bizarroMessage.push_back(revUpper[idx]);
        } else if (c >= 'a' && c <= 'z') {
            int idx = c - 'a';
            bizarroMessage.push_back(revLower[idx]);
        } else {
            bizarroMessage.push_back(c);
        }
    }

    return bizarroMessage;
}

int main(){
    string userInput;
    string testMessage = "Gzpv nv gl blfi ovzwvi, Vzigsormt.\nPozzgf, Yzizwz, Mrpgl.\nOrev olmt zmw kilhkvi!";

    // Call the bizarro function using the test message.
    cout << "---- Test message (decoded/encoded) ----\n";
    cout << bizarro(testMessage) << endl;

    // Loop to translate user messages until they choose to stop
    char again = 'y';
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // clear buffer (in case)
    while (again == 'y' || again == 'Y') {
        cout << "\nEnter a message to translate (whole line accepted):\n";
        getline(cin, userInput);

        cout << "\nBizarro translation:\n";
        cout << bizarro(userInput) << endl;

        cout << "\nTranslate another message? (y/n): ";
        string resp;
        getline(cin, resp);
        if (resp.size() > 0) again = resp[0];
        else again = 'n';
    }

    cout << "Goodbye!\n";
    return 0;
}