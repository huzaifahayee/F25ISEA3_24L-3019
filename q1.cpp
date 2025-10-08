#include <iostream>
#include <conio.h>
using namespace std;

// Function to get length of string without using strlen()
int getLength(char str[])
{
    int length = 0;
    while (str[length] != '\0')
    {
        length++;
    }
    return length;
}

// Function to convert uppercase to lowercase , set as a standard for the checker
char toLowerCase(char character)
{
    if (character >= 'A' && character <= 'Z')
    {
        return character + 32;
    }
    return character;
}

// Function to check if character is alphanumeric , to omit special characters in the checker , like spaces
bool isAlphaNumeric(char character) {
    return (character >= 'a' && character <= 'z') || (character >= 'A' && character <= 'Z') || (character >= '0' && character <= '9');
}

// Function to check if string is palindrome
bool isPalindrome(char str[]) 
{
    int len = getLength(str);
    int left = 0;  // start of the string
    int right = len - 1;  // end of the string

    // to iterate through the string
    while (left < right)
    {
        // Skip special characters from left
        while (left < right && !isAlphaNumeric(str[left])) 
        {
            left++;
        }

        // Skip special characters from right
        while (left < right && !isAlphaNumeric(str[right])) 
        {
            right--;
        }

        // Compare characters 
        if (toLowerCase(str[left]) != toLowerCase(str[right]))
        {
            return false;
        }

        left++;  //moves to right
        right--; //moves to left
    }

    return true;
}

int main() 
{
    char input[1000];
    char ch;

    cout << "=== PALINDROME CHECKER ===" << endl;
    cout << "Enter strings to check if they are palindromes" << endl;
    cout << "Press 'Esc' to quit the program" << endl;
    cout << "===========================" << endl <<endl;

    while (true) 
    {
        cout << "Enter a string: ";

        // Read input character by character
        int i = 0;
        while (true)
        {
            ch = _getch();

            // Check if Esc key is pressed (ASCII 27)
            if (ch == 27)
            {
                cout << "\n\nExiting program... Goodbye!" << endl;
                return 0;
            }

            // Check if Enter key is pressed
            if (ch == 13)
            {
                input[i] = '\0';
                cout << endl;
                break;
            }

            // Check if Backspace is pressed
            if (ch == 8 && i > 0) 
            {
                i--;
                cout << "\b \b";
                continue;
            }

            // Store character if it's not backspace
            if (ch != 8)
            {
                input[i] = ch;
                cout << ch;
                i++;
            }
        }

        // Check if input is empty
        if (i == 0) 
        {
            cout << "Please enter a valid string!" << endl << endl;
            continue;
        }

        // Check and display result
        if (isPalindrome(input)) 
        {
            cout << "Result: Palindrome" << endl;
        }
        else 
        {
            cout << "Result: Not Palindrome" << endl;
        }

        cout << endl;
    }

    return 0;
}