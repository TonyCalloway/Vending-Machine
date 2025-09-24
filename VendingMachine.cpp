//Group 6
// CSCI 2530-001
// Vending Machine Program
// This program simulates the payment section of a vending machine.
// The vending machine only dispenses sodas which are priced at $1.30

#include <iostream>
using namespace std;

// Create an enumeration data type called Money
enum class Money { nickel = 5, dime = 10, quarter = 25, dollar = 100 };

const int MAXSIZE = 26;
const int PRICE = 130;

// Prints price to the screen in the format: $X.XX
// price represents an amount of money, in pennies
void PrintPrice(int price);


// Takes user input (1, 2, 3, 4) and converts it to a Money type
Money ConvertToMoney(int x);

// Prints a word to the screen stating what the Money type is
void PrintMoney(Money x);

// Prints the coins to dispense, which add up to amount
// Note: This will never need to dispense a dollar
void DispenseChange(int amount);

//function above does not allow access to arrayInput
//this function will do so and allow the dispersal of change as it was recieved
void DispenseChangeNew(int amount, int arrayInput[], int count);

int main()
{
	// TODO: Write main program code
	int userInput;
	int arrayInput[MAXSIZE];//create an array to store values input by user
	int count = 0;
	int totalDeposited = 0;

	printf("*** Vending Machine ***\n\n");
	PrintPrice(PRICE);
	cout << endl;
	printf("1: deposit nickel   2: deposit dime   3: deposit quarter   4: deposit dollar   5: cancel transaction\n");
	//while loop with exit through count or total deposit
	while (count < MAXSIZE && totalDeposited < PRICE)
	{
		printf("Enter: > ");
		cin >> userInput;
		cout << endl;

		if (userInput == 5)//creates an exit through userinput
		{
			if (totalDeposited == 0)//gives the first exit print statement
			{
				cout << "Transaction cancelled.\n";
				cout << endl;
			}
			else//uses the new DispenseChangeNew utilizing the dispersal in the way it was recieved
			{
				cout << "Transaction cancelled.\n";
				DispenseChangeNew(totalDeposited, arrayInput, count);
				cout << endl;
			}
			return 0;
		}
		else if (userInput >= 1 && userInput <= 4)
		{
			arrayInput[count] = userInput;//storing the user input into the array and keeping a count
			totalDeposited += (int)ConvertToMoney(userInput);//changes the user input typcast and adds to the tally deposited
			count++;
		}
		
		
		int remaining = PRICE - totalDeposited;//tally the remaining left to pay

		if (remaining > 0)
		{
			printf("Amount left to pay: $%d.%02d\n", remaining / 100, remaining % 100);//anything over 1 is /100, and mod 100 captures
		}																				//captures anything under 1 dollar
	}

	if (totalDeposited >= PRICE)// covers the deposit equallying price and more through dispensing change original function
	{
		printf("Dispensing soda.\n");
		cout << endl;
		if (totalDeposited > PRICE)
		{
			printf("Change owed: $%d.%02d\n", (totalDeposited - PRICE) / 100, (totalDeposited - PRICE) % 100);
			DispenseChange(totalDeposited - PRICE);
		}
	}
	return 0;
}

void PrintPrice(int price)
{
	// TODO: Write code for the printPrice function
	//Gives the user a printout of how much the total price is
	printf("Deposit $%d.%02d for a soda.\n", PRICE / 100, PRICE % 100);
}

void DispenseChange(int amount)//The order recieved to dispersed is not needed so the amount is dispered highest to lowest value
{
	// TODO: Write code for the DispenseChange function
	int quarters = amount / 25;
	amount %= 25;
	int dimes = amount / 10;
	amount %= 10;
	int nickels = amount / 5;
	amount %= 5;

	cout << "Returning: \n";
	cout << ">>";
	if (quarters > 0 && quarters < 2)
	{
		cout << " quarter ";
	}
	else if (quarters > 1 && quarters < 3)
	{
		cout << " quarter  quarter ";
	}
	else if (quarters > 2)//quarter can only go to 3 in max change dispersal (25 nickels + 1 dollar = 225 = 95 change
	{					  // hence max is 3 quarters 2 dimes
		cout << " quarter  quarter  quarter ";
	}
	if (dimes > 0 && dimes < 2)
	{
		cout << " dime ";
	}
	else if (dimes > 1 && dimes < 3)//max 2 dimes
	{
		cout << " dime  dime ";
	}
	if (nickels > 0 && nickels < 2)
	{
		cout << " nickel ";
	}
	else if (nickels > 1)//max nickels
	{
		cout << " nickel  nickel ";
	}
		cout << endl;
}

void DispenseChangeNew(int amount, int arrayInput[], int count)//3 parameters, amount to disperse, the array it was input and the count
{															   //disperses through function call of print money, which converts to money through
	if (amount > 0)											   //through the array used to store the userInput. 
	{														   //this will disperse the money in the order it was recieved
		int a = 0;
		cout << "Returning: \n";
		cout << ">> ";
		while (a < count)
		{
			PrintMoney(ConvertToMoney(arrayInput[a]));
			cout << " ";
			a++;
		}
	}
}
Money ConvertToMoney(int x)//convert to money using switch case and removed breaks 
{						   //due to Instructor Hoggard's directions
	// TODO: Write code for the ConvertToMoney function
	switch (x)
	{
	case 1:
		return Money::nickel;
	case 2:
		return Money::dime;
	case 3:
		return Money::quarter;
	case 4:
		return Money::dollar;
	}
}



void PrintMoney(Money x)//if else to cover the printing money through identifying enumeration class
	// TODO: Write code for the PrintMoney function
{
	if (x == Money::nickel)
		cout << "nickel ";
	else if (x == Money::dime)
		cout << "dime ";
	else if (x == Money::quarter)
		cout << "quarter ";
	else if (x == Money::dollar)
		cout << "dollar ";
}