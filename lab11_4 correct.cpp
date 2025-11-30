#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <limits>

using namespace std;

// --- Function declarations ---
int showMenu();
string inputFileName(const string& prompt);
bool fileExists(const string& filename);
void processFile(const string& inputName, const string& outputName);
void countInLine(const string& line, int& positives, int& negatives, int& zeros, int& words);

// --- Main ---
int main() {
    while (true) {
        int option = showMenu();

        if (option == 2) {
            cout << "\nThank you for using the program. Goodbye!\n";
            return 0;
        }

        string inputName = inputFileName("Enter input file name: ");
        string outputName = inputFileName("Enter output file name: ");

        if (!fileExists(inputName)) {
            cout << "\nError: Input file does not exist!\n";
            continue;
        }

        processFile(inputName, outputName);
        cout << "\nDone! Results written to: " << outputName << "\n\n";
    }
}

// --- Menu ---
int showMenu() {
    cout << "\n===========================================\n";
    cout << "|                 M E N U                 |\n";
    cout << "===========================================\n";
    cout << "| 1 - Process a text file                 |\n";
    cout << "|     Read numbers, zeros, negatives,     |\n";
    cout << "|     and words from each line.           |\n";
    cout << "|     Write results to another file.      |\n";
    cout << "|                                         |\n";
    cout << "| 2 - Exit the program                     |\n";
    cout << "===========================================\n";
    cout << "Please enter your choice (1 or 2): ";

    int choice;
    while (!(cin >> choice) || choice < 1 || choice > 2) {
        cout << "Invalid choice! Enter 1 or 2: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return choice;
}

// --- Read file name ---
string inputFileName(const string& prompt) {
    cout << prompt;
    string name;
    cin >> name;
    return name;
}

// --- Check if file exists ---
bool fileExists(const string& filename) {
    ifstream f(filename);
    return f.good();
}

// --- Process entire file line by line ---
void processFile(const string& inputName, const string& outputName) {
    ifstream fin(inputName);
    ofstream fout(outputName);

    string line;
    int lineNumber = 1;

    while (getline(fin, line)) {
        int pos = 0, neg = 0, zero = 0, words = 0;

        countInLine(line, pos, neg, zero, words);

        // --- «аписуЇмо результати дл€ кожного р€дка ---
        fout << "Line " << lineNumber++ << ":\n";
        fout << "  Positive numbers: " << pos << "\n";
        fout << "  Negative numbers: " << neg << "\n";
        fout << "  Zeros: " << zero << "\n";
        fout << "  Words: " << words << "\n\n";
    }
}

// --- Count numbers and words in one line ---
void countInLine(const string& line, int& positives, int& negatives, int& zeros, int& words) {
    // --- ≤н≥ц≥ал≥зац≥€ л≥чильник≥в ---
    positives = negatives = zeros = words = 0;

    stringstream ss(line);
    string token;

    while (ss >> token) {
        bool isNumber = true;

        // --- ѕерев≥рка, чи Ї токен числом ---
        for (int i = 0; i < (int)token.size(); i++) {
            if (i == 0 && (token[i] == '-' || token[i] == '+'))
                continue; // знак дозволений

            if (!isdigit(token[i])) {
                isNumber = false;
                break;
            }
        }

        // --- якщо токен Ч число ---
        if (isNumber) {
            long long value = stoll(token);

            if (value > 0) positives++;
            else if (value < 0) negatives++;
            else zeros++;
        }
        // --- ≤накше Ч слово ---
        else {
            words++;
        }
    }
}
