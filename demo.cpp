#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

bool isVowel(char ch) {
    ch = tolower(ch);
    return (ch=='a'||ch=='e'||ch=='i'||ch=='o'||ch=='u');
}

int main() {
    ofstream out("demo.txt");
    char text[500];

    cout << "Enter data to store in file:\n";
    cin.getline(text, 500);

    out << text;
    out.close();

    ifstream in("demo.txt");

    char data[500];
    in.getline(data, 500);
    in.close();

    int vowels = 0, consonants = 0, digits = 0;

    for (int i = 0; data[i] != '\0'; i++) {
        if (isalpha(data[i])) {
            if (isVowel(data[i])) vowels++;
            else consonants++;
        }
        else if (isdigit(data[i])) digits++;
    }

    cout << "\nVowels: " << vowels;
    cout << "\nConsonants: " << consonants;
    cout << "\nDigits: " << digits;

    // Word length calculation
    int maxLen = 0, minLen = 100, len = 0;

    for (int i = 0; ; i++) {
        if (data[i] == ' ' || data[i] == '\0') {
            if (len > 0) {
                maxLen = max(maxLen, len);
                minLen = min(minLen, len);
                len = 0;
            }
            if (data[i] == '\0') break;
        } else len++;
    }

    cout << "\nMaximum Word Length: " << maxLen;
    cout << "\nMinimum Word Length: " << minLen;

    // Search
    char search[50];
    cout << "\n\nEnter word to search: ";
    cin >> search;

    if (strstr(data, search))
        cout << "Word Found!";
    else
        cout << "Word Not Found!";

    // Replace
    char find[50], replace[50];
    cout << "\n\nEnter word to replace: ";
    cin >> find;
    cout << "Enter new word: ";
    cin >> replace;

    char result[500] = "";
    char *pos;
    char temp[500];
    strcpy(temp, data);

    while ((pos = strstr(temp, find)) != NULL) {
        strncat(result, temp, pos - temp);
        strcat(result, replace);
        strcpy(temp, pos + strlen(find));
    }
    strcat(result, temp);

    ofstream out2("demo.txt");
    out2 << result;
    out2.close();

    cout << "\nUpdated File Content:\n" << result;

    return 0;
}
