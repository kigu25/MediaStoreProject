#include "storeHandler.h"

storeHandler::storeHandler(MediaStore& mediaStore) : mediaStore(mediaStore)
{
	this->running = true;
	this->menuChoice = -1;
}


storeHandler::~storeHandler()
{
}


void storeHandler::storeLoop()
{
	while (running == true)
	{
		clearScreen();

		showMainMenu();
		cout << '\n' << "What do you want to do? : ";
		cin >> this->menuChoice;
		menuChoiceHandler(menuChoice);
	}
}


void storeHandler::showMainMenu()
{
	cout << "-- Storehandler --" << '\n' << endl;
	cout << "1. Handle customers" << endl;
	cout << "2. Handle media items" << endl;
	cout << "3. Handle rentals" << '\n' << endl;
	cout << "0. Exit program" << endl;

}


void storeHandler::menuChoiceHandler(int menuChoice)
{
	switch (menuChoice)
	{
	case 0:
		this->running = false;
		break;

	case 1:
		showCustomerMenu();
		break;

	case 2:
		showMediaMenu();
		break;

	case 3:
		showRentalMenu();
		break;
	
	}
}


void storeHandler::showCustomerMenu()
{
	int subChoice = -1;
	while (subChoice != 0)
	{
		clearScreen();

		cout << "--- Customer menu ---" << '\n' << endl;

		cout << "1. Add customer" << endl;
		cout << "2. Remove customer" << endl; // TODO: Should not be able to remove customer if rented obj.
		cout << "3. List all customers" << endl;
		cout << "4. Get info aobut customer" << '\n' << endl;
		cout << "0. Back" << endl;

		cout << '\n' << "What do you want to do? : ";
		cin >> subChoice;

		switch (subChoice)
		{
		case 0:
			break;

		case 1:
			addCustomerCase();
			break;

		case 2:
			clearScreen();
			cout << "-- Remove a customer --" << '\n' << endl;
			removeCustomerCase();
			break;

		case 3:
			clearScreen();
			cout << "All customers: " << '\n' << endl;
			mediaStore.getAllCustomers();
			break;

		case 4:
			int customerIDCase = 0;
			clearScreen();

			cout << "--- Info about customer ---" << '\n' << endl;
			cout << "Enter customerID:";
			cin >> customerIDCase;

			clearScreen();

			cout << "--- Info about customer ---" << '\n' << endl;
			mediaStore.getInfoAboutCustomer(customerIDCase);
			break;
		}

		if (subChoice!=0)
		{
			cout << '\n' << "Press enter to continue...";
			cin.ignore(1000, '\n');
			cin.get();
		}
	}
}
	

void storeHandler::showMediaMenu()
{
	int subChoice = -1;
	while (subChoice != 0)
	{
		clearScreen();

		cout << "--- Media menu ---" << '\n' << endl;

		cout << "1. Add media to store" << endl;
		cout << "2. Remove media from store" << endl;
		cout << "3. List all media in store" << endl;
		cout << '\n' << "0. Back" << endl;

		cout << '\n' << "What do you want to do? : ";
		cin >> subChoice;

		switch (subChoice)
		{
		case 0:
			break;

		case 1:
			showAddMediaMenu();
			break;

		case 2:
			int mediaID;

			clearScreen();

			cout << "--- Remove media from the store ---" << '\n' << endl;
			cout << "Enter the ID to be removed: ";
			cin >> mediaID;
			
			

			if (mediaStore.removeMediaFromHandler(mediaID))
			{
				clearScreen();
				cout << "--- Remove media from the store ---" << '\n' << endl;
				cout << "Media with ID:" << mediaID << " succesfully removed from the store." << endl;
			}
			else {
				clearScreen();
				cout << "ERROR: Could not remove media with ID:" << mediaID << '\n' << "It's either currently rented or does not exist." << endl;
			}
			break;

		case 3:
			clearScreen();
			cout << "--- List all medias ---" << '\n' << endl;
			mediaStore.getAllMediaInStore();
			break;
		}
		if (subChoice != 0)
		{
			cout << '\n' << "Press enter to continue...";
			cin.ignore(1000, '\n');
			cin.get();
		}
	}
}


void storeHandler::showAddMediaMenu()
{
	int subChoice = -1;
	while (subChoice != 0)
	{
		clearScreen();

		cout << "--- Add media menu ---" << '\n' << endl;

		cout << "1. Movie" << endl;
		cout << "2. Book" << endl;
		cout << "3. Audiobook" << '\n' << endl;
		cout << "0. Back" << endl;

		cout << '\n' << "What do you want to add? : ";
		cin >> subChoice;

		switch (subChoice)
		{
		case 0:
			break;

		case 1:
			addMovie();
			break;

		case 2:
			addBook();
			break;

		case 3:
			addAudiobook();
			break;
		}

		if (subChoice != 0)
		{
			cout << '\n' << "Press enter to continue...";
			cin.ignore(1000, '\n');
			cin.get();
		}

	}	
}


void storeHandler::showRentalMenu()
{
	int subChoice = -1;
	while (subChoice != 0)
	{
		clearScreen();

		cout << "--- Rental menu ---" << '\n' << endl;

		cout << "1. Create a rental" << endl;
		cout << "2. Return rental" << endl;
		cout << "3. List all rentals" << endl;
		cout << '\n' << "0. Back" << endl;

		cout << '\n' << "What do you want to do? : ";
		cin >> subChoice;

		switch (subChoice)
		{

		case 0:
			break;

		case 1:
			createRentalCase();
			break;

		case 2:
			returnRentalCase();
			break;

		case 3:
			clearScreen();
			cout << "--- List all rentals ---" << '\n' << endl;

			mediaStore.getAllRentalsFromFile();
			break;
		}

		if (subChoice != 0)
		{
			cout << '\n' << "Press enter to continue...";
			cin.ignore(1000, '\n');
			cin.get();
		}
	}
}


// -- Longer code-blocks is placed below as functions to keep the code cleaner.

void storeHandler::addCustomerCase()
{
	string firstName;
	string surname;
	string ageStr;
	string customerIDStr;
	int age = 0;
	int customerID = 0;

	clearScreen();
	cout << "-- Add a customer --" << '\n' << endl;

	cout << "Firstname:";
	cin >> firstName;

	cout << "Surname:";
	cin >> surname;

	cout << "Age:";
	cin >> ageStr;

	cout << "CustomerID:";
	cin >> customerIDStr;


	// Fail-safe if input is not correct.
	try
	{
		age = stoi(ageStr);
		customerID = stoi(customerIDStr);

	} catch (std::exception&) {
		clearScreen();
		cout << '\n' << "ERROR: Only use numbers when entering Age & ID." << endl;
		return;
	}

	for (char c : firstName)
	{
		if (!isalpha(c))
		{
			cout << '\n' << "ERROR: Only use alphabetical letters! " << '\n' << "You entered firstname : " << firstName << endl;
			return;
		}
	}

	for (char c : surname)
	{
		if (!isalpha(c))
		{
			cout << '\n' << "ERROR: Only use alphabetical letters! " << '\n' << "You entered surname: " << surname << endl;
			return;
		}
	}

	//Adding the customer after all "checks" have passed.
	if (mediaStore.addCustomer(firstName, surname, age, customerID))
	{
		clearScreen();
		cout << "Customer added succesfully." << endl;

	} else {
		cout << '\n' << "ERROR: Customer already exists or could not be added..." << endl;
	}
}


void storeHandler::removeCustomerCase()
{
	int customerID = 0;
	string customerIDStr = "";

	clearScreen();
	cout << "-- Remove a customer --" << '\n' << endl;

	cout << "Enter the customer's ID:";
	cin >> customerIDStr;


	// Fail-safe if input is not correct.
	try
	{
		customerID = stoi(customerIDStr);

	} catch (const std::exception&) {
		clearScreen();
		cout << '\n' << "ERROR: Only use numbers when entering customerID" << endl;
		return;
	}

	// Try to remove customer from system.
	if (!mediaStore.removeCustomer(customerID))
	{
		cout << '\n' << "ERROR: Customer does not exists or could not be removed..." << endl;
	}
	else {
		clearScreen();
		cout << "-- Remove a customer --" << endl;
		cout << '\n' << "Customer removed succesfully from the system." << endl;
	}
}


void storeHandler::createRentalCase()
{
	int customerID;
	int mediaID;

	clearScreen();
	cout << "-- Create a rental --" << '\n' << endl;

	cout << "MediaID:";
	cin >> mediaID;
	cout << "CustomerID:";
	cin >> customerID;

	clearScreen();
	mediaStore.createRental(mediaID, customerID);
}


void storeHandler::returnRentalCase()
{
	int mediaID;

	clearScreen();
	cout << "-- Return a rental --" << '\n' << endl;

	cout << "Enter the ID for the media that's gonna be returned :";
	cin >> mediaID;

	if (mediaStore.returnRental(mediaID))
	{
		clearScreen();
		cout << "Succesfully returned the rental for mediaID: " << mediaID << endl;
	}
}


void storeHandler::addMovie()
{
	string title;
	string genre;
	string director;
	int mediaID;
	int playTime;
	
	clearScreen();
	cout << "-- Add a movie to the store --" << '\n' << endl;

	cout << "Title:";
	cin >> title;
	cout << "Genre:";
	cin >> genre;
	cout << "Director:";
	cin >> director;
	cout << "mediaID (0 for random): ";
	cin >> mediaID;
	cout << "Minutes:";
	cin >> playTime;

	if (!mediaStore.addMovie(title, director, genre, playTime, mediaID))
	{
		cout << "ERROR: Could not add the movie '" << title << "' to the store." << endl;
	}
	else {
		cout << '\n' << "Succesfully added '" << title << "' to the store." << endl;
	}
}


void storeHandler::addBook()
{
	string title;
	string genre;
	string author;
	int mediaID;
	int nrOfPages;

	clearScreen();
	cout << "-- Add a book to the store --" << '\n' << endl;

	cout << "-- Add Book --" << endl;
	cout << "\n" << "Title:";
	cin >> title;
	cout << "Genre:";
	cin >> genre;
	cout << "Author:";
	cin >> author;
	cout << "mediaID (0 for random): ";
	cin >> mediaID;
	cout << "Number of pages:";
	cin >> nrOfPages;

	
	if (!mediaStore.addBook(title, author, genre, nrOfPages, mediaID))
	{
		cout << '\n' << "ERROR: Could not add the book " << title << " to the store." << endl;
	}
	else {
		cout << '\n' << "Succesfully added " << title << " to the store." << endl;
	}
}


void storeHandler::addAudiobook()
{
	string title;
	string genre;
	string author;
	int mediaID;
	int playTime;

	clearScreen();
	cout << "-- Add a audiobook to the store --" << '\n' << endl;

	cout << "\n" << "Title:";
	cin >> title;
	cout << "Genre:";
	cin >> genre;
	cout << "Author:";
	cin >> author;
	cout << "mediaID (0 for random): ";
	cin >> mediaID;
	cout << "Minutes:";
	cin >> playTime;

	if (!mediaStore.addAudioBook(title, author, genre, playTime, mediaID))
	{
		cout << "ERROR: Could not add the audiobook '" << title << "' to the store." << endl;
	}
	else {
		cout << '\n' << "Succesfully added the audiobook '" << title << "' to the store." << endl;
	}
}


void storeHandler::clearScreen()
{
	cout << "\033[3J\033[H\033[2J";
}