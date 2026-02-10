#include <iostream> // for cin, cout, endl
#include <cstdlib>  // for exit()
#include <cmath>    // for pow() function ONLY
// YOU ARE NOT ALLOWED TO INCLUDE ANY OTHER LIBRARY!!! (zero grade penalty)
using namespace std;

// FUNCTION DECLARATIONS: YOU MUST DEFINE AND USE THESE (do not remove):
//      You can declare/define other functions if you like as well,
//      but you must use the 2 functions below.
int bin2d(string binstring);
string dec2bh(string sdec, char bh);

int main ( int argc, char *argv[] ) {
    // checking if exactly 3 arguments are provided
    if (argc != 3) {
        cout << "Usage: converter <options: d2b, d2h, b2d> <value>" <<endl;
        exit(1);
    }
    // arguments are passed as c-strings and stored in c++ string objects
    string option = argv[1];
    string value = argv[2];
    // checking to see what conversion is wanted, if none, return usage error
    if (option == "d2b") {
        cout << "The value in binary is: " << dec2bh(value, 'b') <<endl;
    }
    else if (option == "d2h") {
        cout << "The value in hexadecimal is: " << dec2bh(value, 'h') <<endl;
    }
    else if (option == "b2d") {
        int result = bin2d(value);
        // return -1 and output error if binary string is invalid
        if (result == -1) {
            cout << "Binary value contains non-binary digits." <<endl;
            exit(1);
        }
        cout << "The value in decimal is: " << result <<endl;
    }
    else {
        
        cout << "Usage: converter <options: d2b, d2h, b2d> <value>" << endl;
        exit(1);
    }


    return 0;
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




