// IMPORTANT NOTE TO USER: 
// The only parts of the program that you should change are:
// 1. The function definitions that are currently on lines 30-32.
// 2. The addition of more test cases in the main() function.
// PLEASE LEAVE ALL OTHER CODE (especially the ASSERT_EQUAL() functions) AS-IS!
//
#include <iostream>
#include <cstdlib> 
#include <cmath>
#include <string>
#include <vector>
// YOU ARE NOT ALLOWED TO INCLUDE ANY OTHER LIBRARY!!! (zero grade penalty)

using namespace std;

// FYI, templates are a way to make a variable type "flexible".
// We'll cover these at some point, but for now just leave these alone.
template <typename T>
void ASSERT_EQUAL(T, T);

template <typename T>
void ASSERT_EQUAL(const vector<T>&, const vector<T>&);

// FUNCTION DECLARATIONS: YOU MUST DEFINE AND USE THESE IN THE TESTS (do not remove):
vector<string> split(string target, string delimiter);
int bin2d(string binstring);
string dec2bh(string sdec, char bh);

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
// Pre cond: binstring is a string that contains a binary value of 0 or 1
// post cond: returns the decimal integer value or -1 if invalid
int bin2d(string binstring) {
    int total = 0;
    int power = 1; 

    // processing the string from most sig fig to least sig fig
    for (int i = binstring.length() - 1; i >= 0; i--) {
        char digit = binstring[i];

        if (digit == '1') {
            total = total + power;
        } else if (digit != '0') {
            // if something is found that isn't 0 or 1
            return -1;
        }
        // per lab requirements to avoid using pow()
        power = power * 2;
    }
    return total;
}
// pre cond: sdec is a string representing a decimal number, and bh is b or h
// post cond: returns a string of the converted number to binary or hex 
string dec2bh(string sdec, char bh) {
    int num = stoi(sdec);
    // accouting for 0, the special case
    if (num == 0) {
        return "0";
    }

    string result = "";
    int base = 2; // for binary, the base is 2
    if (bh == 'h') {
        base = 16;
    }

    string map = "0123456789ABCDEF";
    //decimal 10 to other bases conversion method
    while (num > 0) {
        int remainder = num % base;

        result = map[remainder] + result;

        num = num / base;

    }

    return result;

}


int main() {
    cout << "Testing split..." << endl;    
    vector<string> answer;

    // Testing split function
    answer = {"Apples", "Bananas", "Cherries", "Dragon Fruits", "Elderberries"};
    ASSERT_EQUAL(answer, split("Apples,Bananas,Cherries,Dragon Fruits,Elderberries", ","));

    answer = {"The", "quick", "brown", "fox", "jumps", "over", "the", "lazy", "dog"};
    ASSERT_EQUAL(answer, split("The quick brown fox jumps over the lazy dog", " "));

    answer = {"It w", "s r", "re, I w", "s there."};
    ASSERT_EQUAL(answer, split("It was rare, I was there.", "a"));

    answer = {"Can you hear me?", " - The Machine"};
    ASSERT_EQUAL(answer, split("\"Can you hear me?\" - The Machine", "\""));


    // Feel free to add additional test cases and edge cases
    // answer = {}
    // ASSERT_EQUAL(answer, split("", ""));


    cout << endl << "Testing bin2d..." << endl;
    // Testing binary to decimal
    ASSERT_EQUAL(0, bin2d("0"));
    ASSERT_EQUAL(2, bin2d("10"));
    ASSERT_EQUAL(9,bin2d("1001"));
    ASSERT_EQUAL(45,bin2d("101101"));
    ASSERT_EQUAL(246, bin2d("11110110"));

    cout << "Testing dec2hb..." << endl;
    // Testing decimal to binary
    ASSERT_EQUAL(string("1010"), dec2bh("10", 'b'));
    ASSERT_EQUAL(string("1111"), dec2bh("15", 'b'));
    ASSERT_EQUAL(string("1100100"), dec2bh("100", 'b'));

    // Testing decimal to hex conversion
    ASSERT_EQUAL(string("A"), dec2bh("10", 'h'));
    ASSERT_EQUAL(string("64"), dec2bh("100", 'h')); 

    // Feel free to add additional test cases and edge cases
    // ASSERT_EQUAL(string("64"), dec2bh("100", 'h')); 


    return 0;
}


// Template function to compare expected and actual values.
// If the values match, it prints a "PASSED" message; otherwise, a "FAILED" message.
template <typename T>
void ASSERT_EQUAL(T expected, T actual) {
    if (expected == actual) {
        cout << "PASSED: Expected and actual values are equal: " << expected << endl;
    } else {
        cout << "FAILED: Expected " << expected << " but got " << actual << endl;
    }
}

template <typename T>
void ASSERT_EQUAL(const vector<T>& expectation, const vector<T>& actuality) {
    T expect;
    T actual;
    if (expectation.size() != actuality.size()) {
	    cout << "FAILED: Expected vector of size " << expectation.size() << " but got " << actuality.size() << endl;
	    return;
    }
    for (size_t i = 0; i < min(expectation.size(), actuality.size()); i++) {
	    expect = expectation[i];
	    actual = actuality[i];
    	if (expect == actual) continue;
        cout << "FAILED: With index=" << i << ", Expected " << endl << "\t\"" << expect << "\"\n" << "\tbut got " << endl << "\t\"" << actual << "\"\n";
	    return;
    }

    cout << "PASSED: Expected and actual values are equal:";
    for (const T& expect: expectation) cout << endl << "\t" << expect;
    cout << endl << endl;    
}


