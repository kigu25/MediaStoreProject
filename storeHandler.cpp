#include "storeHandler.h"

storeHandler::storeHandler(MediaStore& mediaStore, MediaHandler& mediaHandler) : mediaStore(mediaStore), mediaHandler(mediaHandler)
{
	this->running = true;
	this->menuChoice = 999;
}

storeHandler::~storeHandler()
{
}

void storeHandler::storeLoop()
{
	while (running == true)
	{
		showMenu();
		cout << '\n' << "What do you want to do? ";
		cout << ":";
		cin >> this->menuChoice;
		menuChoiceHandler(menuChoice);
	}
}
void storeHandler::showMenu()
{
	
	cout << "1. Add customer" << endl;
	cout << "2. Delete customer" << endl;
	cout << "3. Edit customer" << endl;
	cout << "4. Show all customers" << endl;
	cout << "5. Get info about a cusotmer" << endl;

	cout << '\n' << "0. Exit program" << endl;
}

void storeHandler::menuChoiceHandler(int menuChoice)
{
	switch (menuChoice)
	{
	case 0:
		this->running = false;
		break;

	case 1:
		string firstName;
		string surname;
		int age;
		int customerID;

		cout << "Firstname: ";
		cin >> firstName;

		cout << "Surname: ";
		cin >> surname;

		cout << "Age:";
		cin >> age;

		cout << "CustomerID:";
		cin >> customerID;

		Customer* newCustomerObj = new Customer(firstName, surname, age, customerID);
		if (!mediaStore.addCustomer(newCustomerObj))
		{
			delete newCustomerObj;
			cout << "Customer either already exists or could not be added..." << endl;

		}
		break;
	}
	
}
