//// l243084_Question_1.cpp
//// ====================================================================================================
//// PALINDROME CHECKER PROGRAM
//// ----------------------------------------------------------------------------------------------------
//// This program checks whether the entered string or each word in the string is a palindrome.
//// - Non-alphanumeric characters are ignored.
//// - Input is case-insensitive.
//// - Multiple words are handled individually.
//// - Press ESC key anytime to exit.
//// ====================================================================================================
//
//#include <iostream>
//#include <string>
//#include <cctype>
//#include <conio.h>
//#include <windows.h> 
//using namespace std;
//
//// -----------------------------------------------------------
//// Function: setColor
//// Purpose : Sets console text color using Windows API.
//// -----------------------------------------------------------
//void setColor(int color) {
//    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
//}
//
//const int MAX_INPUT_LENGTH = 1000; // Maximum allowed input characters
//
//// ----------------------------------------------------------------------------------------
//// Function: normalizeString
//// Purpose : Removes non-alphanumeric characters and converts all letters to lowercase.
//// ----------------------------------------------------------------------------------------
//string normalizeString(const string& str) {
//    string normalized = "";
//    for (int i = 0; i < str.length(); i++) {
//        if (isalnum(str[i])) {                 // Only keep letters and digits
//            normalized += tolower(str[i]);
//        }
//    }
//    return normalized;
//}
//
//// -------------------------------------------------------------------------------
//// Function: isPalindrome
//// Purpose : Checks whether the given word is a palindrome after normalization.
//// -------------------------------------------------------------------------------
//bool isPalindrome(const string& str) {
//    string cleaned = normalizeString(str);
//
//    if (cleaned.length() <= 1) {          // Single character or empty string is a palindrome
//        return true;
//    }
//
//    int left = 0;
//    int right = cleaned.length() - 1;
//
//    while (left < right) {
//        if (cleaned[left] != cleaned[right]) {
//            return false;
//        }
//        left++;
//        right--;
//    }
//    return true;
//}
//
//// --------------------------------------------------------------------
//// Function: trim
//// Purpose : Removes leading and trailing spaces from a string.
//// --------------------------------------------------------------------
//string trim(const string& str) {
//    if (str.empty()) return str;
//
//    int start = 0, end = str.length() - 1;
//
//    while (start <= end && isspace(str[start])) start++;
//    while (end >= start && isspace(str[end])) end--;
//
//    if (start > end) return "";
//
//    string result = "";
//    for (int i = start; i <= end; i++) {
//        result += str[i];
//    }
//    return result;
//}
//
//// -----------------------------------------------------------------------
//// Function: splitIntoWords
//// Purpose : Splits the input string into words separated by spaces.
//// -----------------------------------------------------------------------
//int splitIntoWords(const string& input, string words[], int maxWords) {
//    string trimmedInput = trim(input);
//    int wordCount = 0;
//    string currentWord = "";
//
//    for (int i = 0; i < trimmedInput.length(); i++) {
//        if (isspace(trimmedInput[i])) {
//            if (!currentWord.empty() && wordCount < maxWords) {
//                words[wordCount++] = currentWord;
//                currentWord = "";
//            }
//        }
//        else {
//            currentWord += trimmedInput[i];
//        }
//    }
//
//    if (!currentWord.empty() && wordCount < maxWords) {
//        words[wordCount++] = currentWord;
//    }
//
//    return wordCount;
//}
//
//// ----------------------------------------------------------------------------------------
//// Function: checkPalindromes
//// Purpose : Checks and displays palindrome results for each word and overall input.
//// ----------------------------------------------------------------------------------------
//void checkPalindromes(const string& input) {
//    const int MAX_WORDS = 100;
//    string words[MAX_WORDS];
//    int wordCount = splitIntoWords(input, words, MAX_WORDS);
//
//    if (wordCount == 0) {
//        setColor(12);
//        cout << "Please enter a valid string.\n" << endl;
//        setColor(7);
//        return;
//    }
//
//    bool allPalindromes = true;
//
//    // If single word, show simple result
//    if (wordCount == 1) {
//        if (isPalindrome(words[0])) {
//            setColor(10);
//            cout << "Result: Palindrome\n" << endl;
//        }
//        else {
//            setColor(12);
//            cout << "Result: Not Palindrome\n" << endl;
//        }
//        setColor(7);
//        return;
//    }
//
//    // Multiple words – show each separately
//    setColor(11);
//    cout << "\nChecking each word:\n";
//    setColor(8);
//    cout << "---------------------------------" << endl;
//
//    for (int i = 0; i < wordCount; i++) {
//        if (isPalindrome(words[i])) {
//            setColor(10); // Green for palindrome
//            cout << "'" << words[i] << "' Palindrome" << endl;
//        }
//        else {
//            setColor(12); // Red for not palindrome
//            cout << "'" << words[i] << "' Not Palindrome" << endl;
//            allPalindromes = false;
//        }
//    }
//
//    setColor(8);
//    cout << "---------------------------------\n";
//    setColor(7);
//
//    // Overall summary
//    if (allPalindromes) {
//        setColor(10);
//        cout << "Overall Result: All words are palindromes.\n" << endl;
//    }
//    else {
//        setColor(12);
//        cout << "Overall Result : Some words are not palindromes.\n" << endl;
//    }
//    setColor(7);
//}
//
//// -------------------------------------------------------------------
//// Function: displayInstructions
//// Purpose : Displays the program title and usage instructions.
//// -------------------------------------------------------------------
//void displayInstructions() {
//    setColor(11);
//    cout << "========================================================================================================================\n";
//    cout << "                                           PALINDROME CHECKER PROGRAM\n";
//    cout << "========================================================================================================================\n\n";
//    setColor(7);
//    cout << "• Enter any string or sentence to check for palindrome(s).\n";
//    cout << "• Multiple words will be checked individually.\n";
//    cout << "• Spaces and special characters are ignored.\n";
//    cout << "• Press ESC key anytime to exit.\n";
//    cout << "________________________________________________________________________________________________________________________\n\n";
//}
//
//// ----------------------------------------------------------------------------------------------------
//// Function: getInputWithEscDetection
//// Purpose : Reads user input from keyboard character-by-character and detects ESC key press.
//// ----------------------------------------------------------------------------------------------------
//bool getInputWithEscDetection(string& input) {
//    input = "";
//    char ch;
//    int charCount = 0;
//
//    while (true) {
//        ch = _getch();
//
//        // ESC key → exit
//        if (ch == 27) {
//            return false;
//        }
//        // Enter key → complete input
//        else if (ch == 13 || ch == 10) {
//            cout << endl;
//            return true;
//        }
//        // Backspace key → delete last character
//        else if (ch == 8 || ch == 127) {
//            if (!input.empty()) {
//                input.pop_back();
//                charCount--;
//                cout << "\b \b";     // visually erase last character
//            }
//        }
//        // Printable character → append to input
//        else if (ch >= 32 && ch <= 126) {
//            if (charCount < MAX_INPUT_LENGTH) {
//                input += ch;
//                charCount++;
//                cout << ch;
//            }
//        }
//    }
//}
//
//// ---------------------------------------------------------------------------------------
//// Function: main
//// Purpose : Main entry point of the program. Displays menu and controls main loop.
//// ---------------------------------------------------------------------------------------
//int main() {
//    string input;
//    displayInstructions();
//
//    while (true) {
//        setColor(14);
//        cout << "Enter a string: ";
//        setColor(7);
//
//        if (!getInputWithEscDetection(input)) {
//            setColor(8);
//            cout << "\n\nExiting program... Goodbye!\n";
//            setColor(7);
//            break;
//        }
//
//        if (trim(input).empty()) {
//            setColor(12);
//            cout << "Please enter a non-empty string.\n" << endl;
//            setColor(7);
//            continue;
//        }
//
//        // Check palindrome(s)
//        checkPalindromes(input);
//
//        setColor(11);
//        cout << "Press ESC to exit or enter another string...\n" << endl;
//        setColor(7);
//    }
//
//    return 0;
//}
