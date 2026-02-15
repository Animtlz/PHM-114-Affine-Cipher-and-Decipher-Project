// Affine Cipher & Decipher.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <cstring>
#include <limits>
using namespace std;
int getTextIndex(char letter, char charSet[], bool inclSpace) {
    if (letter == ' ' && (!inclSpace)) { // if the space isn't being ciphered/deciphered return -1 so that the program knows its a space
        return -1;
    }
    for (int i = 0; charSet[i] != '\0';i++) {
        if (charSet[i] == letter || (char)((int)charSet[i] + 32) == letter) {
            return i; // loops through charSet array and checks if the letter is found or not and then returns its index
        }

    }
    cout << "Error : characters not in character set "; // if you write a letter not in the charSet it gives an error and closes
    exit(0);
}

int decipherIndex(int b, int inverse, int index, bool inclSpace, int charSize) {
    int firstHalf = inverse * (index - b); // the deciphering formula  inverse x (index of letter - key b)
    return ((firstHalf % charSize) + charSize) % charSize; // it gets the correct remainder for the number and makes it positive so that it is valid and can be used
    /*
        the first %charSize gets the values in the alphabet range
        the + charSize shifts the negative values and makes them in positive range
        the last %charSize makes sure that the values at the and are in the alphabet range
    */
}
int main()
{
    char charSet[]{ 'A','E','I','O','U','F','G','L','M','N','P','S','T','V','H','K','R', ' ', '\0' }; // the basic charset including the space
    int a, b, operation; // keys a,b and the operation that will be performed (0 for ciphering / 1 for deciphering)
    char text[50]; // text to be ciphered / deciphered
    int textIndex[50]; // an array containing the indices for every letter in the alphabet
    char charPrint; // character that will be printed
    bool includeSpaceInCipher; // will the space character be included as text to be ciphered / deciphered?
    char inclSpace; // takes input from user
    int charSize = 17; // size of the characters that are to be ciphered / deciphered
    int inverse = 0; //  the inverse number that will be used for deciphering
    cout << "Before we start.. do you want to include an empty space as part of the cipher (it will make no visible difference)? Y/N  : ";
    // you can have it include space in cipher or not but it wont make a difference
    cin >> inclSpace;
    if (inclSpace == 'Y' || inclSpace == 'y') { // if you choose y we will include the space as a character to be ciphered
        cout << "Ok space will be included as a character to be ciphered / deciphered\n";
        includeSpaceInCipher = true; // space will be ciphered
    }
    else {
        cout << "Ok space will NOT be included as a character to be ciphered / deciphered\n";
        includeSpaceInCipher = false; // space wont be ciphered
    }
    if (includeSpaceInCipher) {
        charSize = 18; // charsize is the number of characters that we will mod to get the index for the letter after ciphering / deciphering
        // it will stay 17 (17 letters) if the space won't be ciphered and it will be 18 if the space is to be ciphered
    }
    cout << "Enter A : "; // y = ax + b
    cin >> a; // key A for ciphering / deciphering
    cout << "Enter B : ";
    cin >> b; // key B for ciphering / deciphering
    cout << "Enter Text : ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');  // ignore any leftover newlines from previous cin so that cin.getLine() doesn't bug out
    cin.getline(text, 50); // get the text that is going to be ciphered / deciphered

    cout << "Enter Operation : 0 for Ciphering and 1 for Deciphering : "; // ask user for what operation to perform on the number (cipher/decipher)
    cin >> operation; // takes user input for the operation
    if (operation == 0) { // CIPHERING
        for (int i = 0; text[i] != '\0';i++) {
            textIndex[i] = getTextIndex(text[i], charSet, includeSpaceInCipher); // gets the index for every character in the word and stores it in another array
            if (textIndex[i] == -1 && (!includeSpaceInCipher)) {// if the space isn't ciphered it will cout a normal space character without ciphering it
                // textIndex[i] would be -1 if the character is a space/whiteline
                cout << " ";
            }
            else {
                textIndex[i] = (a * textIndex[i] + b) % charSize; // y = (ax+b)%numberoflettersinalphabet   number of letter in alphabet is charsize
                // a and b are inputted by the user
                charPrint = charSet[textIndex[i]]; // gets the character for the new index
                cout << charPrint; // prints the character or letter thats found by the index
            }
        }
    }
    else if (operation == 1) { // DECIPHERING
        for (int i = 0; text[i] != '\0';i++) {
            textIndex[i] = getTextIndex(text[i], charSet, includeSpaceInCipher); // gets the text index for every character in the word and stores it in another array
        }
        while (((a * inverse) % charSize) != 1) { // so it gets inverse to decipher
            inverse++; // tries every number and checks if the inverse is the correct modular inverse and if the result is an integer
            if (inverse > charSize) { // fail case in case there is no inverse it stops when the inverse exceeds the character size
                cout << "Error : No inverse exists"; // if there is no inverse it gives error and terminates the program
                exit(0);
            }
        }
        cout << "INVERSE = " << inverse << endl; // prints the inverse
        for (int i = 0; text[i] != '\0'; i++) {
            if (textIndex[i] == -1 && (!includeSpaceInCipher)) { // if the space isnt deciphered print a normal space
                cout << " ";
            }
            else {
                textIndex[i] = decipherIndex(b, inverse, textIndex[i], includeSpaceInCipher, charSize); // decipher the text using the inverse and the keys
                charPrint = charSet[textIndex[i]]; // gets the letters from their respective indices in the textIndex array and stores them in variable charPrint for every character to be printed
                cout << charPrint; // prints every letter 
            }
        }
    }
    return 0;
}