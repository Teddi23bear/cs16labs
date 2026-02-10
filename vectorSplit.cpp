#include <iostream> // for cin, cout
#include <vector>   // for vector
#include <string>   // for getline()
// YOU ARE NOT ALLOWED TO INCLUDE ANY OTHER LIBRARY!!! (zero grade penalty)
using namespace std;

// FUNCTION DECLARATION: YOU MUST DEFINE AND USE THIS (do not remove):
//      You can declare/define other functions if you like as well,
//      but you must use function split() below.
vector<string> split(string target, string delimiter);

int main() {
    string target, delimiter;
    
    // Getting string and delimiter from user--using getline instead of the typical cin <<... to account for if the user enters a space
    cout << "Enter string to split: " <<endl;
    getline(cin, target);
    cout << "Enter delimiter string: " <<endl;
    getline(cin, delimiter);

    //Declaring the vector with the split function, which stores the resulting strings in a vector
    vector<string> substrings = split(target, delimiter);

    int substringCount =  substrings.size(); 

    // The case if there are no substrings.
    if (substringCount == 0) {
        cout << "No substrings." <<endl;

    //The else statement to print if there are substrings
    } else {
        cout << "The substrings are: ";
            for (int i =0; i < substringCount; i++){
                cout << "\"" << substrings[i] << "\"";
                // printing a comma b/w elements
                if (i < substringCount - 1){
                    cout << ", ";
                }

            }
            cout << endl;
    }
    return 0;
}
//Pre cond: target is the string to be divided, the delimiter is what separates them
//Post cond: returns a vector of strings in which target was divided into strings that were separated by delimiter.

vector<string> split(string target, string delimiter) {
    vector<string> output;
    int start = 0;
    
    // checking to see if the target is empty
    if (target.length() == 0) {
        return output;
    }
   // loop infinetly until there is no more delimiter
    while (true) {
        int foundPosition = target.find(delimiter, start);

        if (foundPosition < 0) {
            break; // Ends program if it finds no more delimeters
    }
        // Only adds to vector if the string isn't empty
        string token = target.substr(start, foundPosition - start);
        if (token != "") {
            output.push_back(token);
        }
        // Moving the start index past the found delimiter
        start = foundPosition + delimiter.length();

    }
    // Final check after loop
    string lastToken = target.substr(start);
    if (lastToken != "") {
        output.push_back(lastToken);
    }
    return output;
}

