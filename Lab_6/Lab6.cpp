/*******************
Cayden Mayfield
Computer Science Fall 2025
Due Date 12/2/2025
Lab 6: Binary into Decimal Conversion
Description: Reads binary numbers from a file, converts them to decimal, and displays the results in a formatted table.
********************/

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

// This line lets us use standard C++ features like cout and cin without typing std:: every time.
using namespace std;

// Constants for formatting the output table widths.
// 
// Using 'const int' makes these numbers easy to change in one place.
const int ColumnW1 = 15;

const int ColumnW2 = 25;

// Function prototype: Tells the compiler that this function exists and will be defined later.

void printbinarytodecimal_table();

// Function prototype: Converts a text string made of '0's and '1's into a standard number (integer).

int convertdecimaltoequivalent(const string& binaryString);

int main()
{
	// Opens the input file named "BinaryIn.dat".
	// 'ifstream' means Input File Stream.

	ifstream inFile;
	

	inFile.open("BinaryIn.dat");

	// Checks if the file opened successfully.
	// If the file is bad (e.g., missing), it prints an error and stops the program.

	if (!inFile)
	{
		cout << "Error opening file BinaryIn.dat" << endl;
		return 1; // Exits the program with an error code (1 typically means an error occurred).
	}

	// Call our function to print the nice table header before we start processing data.

	printbinarytodecimal_table();

	char ch; // A variable to hold a single character read from the file.

	string binaryString; // A variable to build the current binary number as a string of characters.

	bool invalid = false; // A "flag" (boolean switch) to remember if we found any bad characters in the current line.
	bool started = false; // A flag to track if we have started reading actual binary digits yet on the current line.
	int space = 0; // A counter to track spaces found within a binary number (which is invalid).

	// The main loop: Reads the file character by character until the end of the file.

	while (inFile.get(ch))
	{
		if (ch == '\n') // Check if we hit the end of a line. This usually means the end of a binary number entry.

		{
			if (binaryString.empty())
			{
				// If the line was empty or just spaces, print an error and move on.

				cout << setw(ColumnW1) << left << "Bad digit on input" << endl;
			}

			else if (invalid)
			{
				// If we previously flagged this line as having invalid characters (like a '2' or 'a' or a space mid-number).

				cout << setw(ColumnW1) << left << "Bad digit on input" << endl;
			}
			else
			{
				// If the line was perfectly valid, we convert the binary string to a decimal integer and print the result.

				int decimalValue = convertdecimaltoequivalent(binaryString);

				// 'setw' sets the width for the next output; 'left'/ 'right' justifies the text within that width.

				cout << setw(ColumnW1) << left << binaryString << setw(ColumnW2) << right << decimalValue << endl;
			}

			// Reset all our tracker variables (flags and strings) so we are ready to process the NEXT line correctly.

			binaryString.clear(); // Empty the string

			invalid = false;

			started = false;

			space = 0;
		}

		else if (ch == ' ' || ch == '\t') // Check for spaces or tabs.
		{
			if (started)
			{
				space++;
				if (space >= 1)
				{
					// If we already started reading digits ('started' is true) and THEN found a space, it's invalid input.
					invalid = true;
				}
			}
		}
		else if (ch == '0' || ch == '1') // Check if the character is a valid binary digit.
		{
			started = true; // We've officially started reading the number.

			space = 0; // Reset space counter because we found a digit.

			binaryString += ch; // Append the valid digit to our string.

		}
		else
		{
			// If none of the above (not \n, not space/tab, not 0/1), it's a completely invalid character.

			invalid = true; // Set the error flag for this line.
		}
	}

	// This block handles the very last line of the file, in case the file doesn't end with a newline character (\n).

	if (!binaryString.empty())

	{
		if (invalid)
		{
			cout << setw(ColumnW1) << left << "Bad digit on input" << endl;
		}
		else
		{
			// Process the final valid line of data.
			int decimalValue = convertdecimaltoequivalent(binaryString);
			cout << setw(ColumnW1) << left << binaryString << setw(ColumnW2) << right << decimalValue << endl;
		}
	}

	inFile.close(); // Important: Always close the file when you are done using it.
	return 0; // The program finished successfully!
}

// Function Definition: Prints a neat table header.
/*
Function: printbinarytodecimal_table()
Precondition: Gotta make sure the computer screen or whatever is ready to show stuff.
Postcondition: Pops the  table title up on the screen with a line of dashes under it.
*/
void printbinarytodecimal_table()
{
	cout << setw(ColumnW1) << left << "Binary Number" << setw(ColumnW2) << right << "Decimal Equivalent" << endl;

	// Prints a line of dashes to underline the headers.
	cout << string(ColumnW1 + ColumnW2, '-') << endl;
}

// Function Definition: Converts a string of 0s and 1s into a decimal integer.


	
/*

Function: converttodecimalValue(const string& binaryString)
Precondition: The binaryString has to be only '0's and '1's. If there's any other junk in there, the function will probably freak out.
Postcondition: It spits out the right decimal number that the binary string represents.
 */
int convertdecimaltoequivalent(const string& binaryString)
{
	int decimalequivalent = 0; // This variable will store our final result (starts at zero).
	const char conversionChartoInt = '0'; // A constant used to easily convert the character '0' or '1' into the integer 0 or 1.

	// A 'for-each' loop that iterates through every character 'b' in the 'binaryString'.
	for (char b : binaryString)
	{
		// This is the core binary conversion math:
		// Multiply the running total by 2 
		// then add the value of the current digit.
		// Example: '1' - '0' gives the integer 1. '0' - '0' gives the integer 0.
		decimalequivalent = decimalequivalent * 2 + (b - conversionChartoInt);
	}
	return decimalequivalent; // Send the final integer value back to the main function.
}




   
