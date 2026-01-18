#include "MediaStore.h"

using namespace std;

MediaStore::MediaStore(MediaHandler& mediaHandler) : mediaHandler(mediaHandler)
{
	this->rentalCapacity = 20;
	this->nrOfRentals = 0;
	this->rentalSearchPath = "Data/rentals.txt";
	this->customerSearchPath = "Data/customers.txt";
	this->mediaSearchPath = "Data/media.txt";

	pRentals = new RentItem * [rentalCapacity] {};
	CustomerVector.reserve(10);

}

MediaStore::~MediaStore()
{
	for (int i = 0; i < nrOfRentals; i++)
	{
		delete pRentals[i];
	}
	for (int i = 0; i < CustomerVector.size(); i++)
	{
		delete CustomerVector[i];
	}
	delete[] pRentals;
	CustomerVector.clear();
}

bool MediaStore::addCustomer(string firstName, string surname, int age, int customerID)
{
	if (getCustomerExists(customerID))
	{
		return false;
	}

	Customer* newCustomer = new Customer(firstName, surname, age, customerID);

	CustomerVector.push_back(newCustomer);
	saveCustomerToFile(newCustomer);
	return true;
	
}
	

bool MediaStore::removeCustomer(int customerID)
{
	
	for (int i = 0; i < CustomerVector.size(); i++)
	{
		if (CustomerVector[i]->getCustomerID() == customerID)
		{
			if (CustomerVector[i]->getCustomerNrOfRentals() > 0)
			{
				return false;
			}

			delete CustomerVector[i];
			CustomerVector.erase(CustomerVector.begin() + i);
			removeCustomerFromFile(customerID);
			return true;
		}
	}
	
	return false;
}

void MediaStore::getAllCustomers() const
{
	for (int i = 0; i < CustomerVector.size(); i++)
	{
		cout << CustomerVector[i]->CustomerToString() << endl;
	}
}

bool MediaStore::getCustomerExists(int customerID) const
{
	for (int i = 0; i < CustomerVector.size(); i++)
	{
		if (CustomerVector[i]->getCustomerID() == customerID)
		{
			return true;
		}
	}
	return false;
}

Customer* MediaStore::getCustomerIndex(int customerID) const
{
	for (int i = 0; i < CustomerVector.size(); i++)
	{
		if (CustomerVector[i]->getCustomerID() == customerID)
		{
			return CustomerVector[i];
		}
	}
	return nullptr;
}

void MediaStore::getInfoAboutCustomer(int customerID) const
{
	Customer* customer = getCustomerIndex(customerID);
	if (customer == nullptr)
	{
		cout << "Error: CustomerID " << customerID << " not found in the system, please enter a valid ID." << endl;
		return;

	} else {
		cout << customer->CustomerToString() << endl;
	}

	for (int i = 0; i < nrOfRentals; i++)
	{
		if (pRentals[i]->getRentedCustomerID() == customerID)
		{
			int mediaID = pRentals[i]->getRentedMediaID();
			mediaHandler.getInfoAboutMedia(mediaID);
		}
	}

}

bool MediaStore::addMovie(const string& title, const string& director, const string& genre, int playTime)
{
	Movie* newMovie = new Movie(title, director, genre, playTime);
	if (!mediaHandler.addNewMedia(newMovie))
	{
		delete newMovie;
		return false;
	}
	saveMediaToFile(newMovie);
	return true;
}

bool MediaStore::addBook(const string& title, const string& author, const string& genre, int nrOfPages)
{
	Book* newBook = new Book(title, author, genre, nrOfPages);
	if (!mediaHandler.addNewMedia(newBook))
	{
		delete newBook;
		return false;
	}
	saveMediaToFile(newBook);
	return true;
}

bool MediaStore::addAudioBook(const string& title, const string& author, const string& genre, int playTime)
{
	AudioBook* newAudioBook = new AudioBook(title, author, genre, playTime);
	if (!mediaHandler.addNewMedia(newAudioBook))
	{
		delete newAudioBook;
		return false;
	}
	saveMediaToFile(newAudioBook);
	return true;
}

bool MediaStore::getMediaAvailability(int mediaID)
{
	if (!mediaHandler.mediaExists(mediaID))
	{
		return false;
	}

	for (int i = 0; i < nrOfRentals; i++)
	{
		if (pRentals[i]->getRentedMediaID() == mediaID)
		{
			return false;
		}
	}
	return true;
}

void MediaStore::getAllMediaInStore()
{
	mediaHandler.getAllMedia();
}


bool MediaStore::removeMediaFromHandler(int mediaID)
{
	if (!getMediaAvailability(mediaID))
	{
		return false;
	}
	if (!mediaHandler.removeMedia(mediaID))
	{
		return false;
	}

	removeMediaFromFile(mediaID);
	return true;
}

bool MediaStore::createRental(int mediaID, int customerID)
{

	if (getMediaAvailability(mediaID))
	{
		if (getCustomerExists(customerID))
		{
			if (nrOfRentals >= rentalCapacity)
			{
				expandArray();
			}

			Customer* customer = getCustomerIndex(customerID);
			if (customer->getCustomerNrOfRentals() >= 3)
			{
				cout << "ERROR: Please return one of your active rentals before renting anything else!" << endl;
				return false;
			}
			else {
				customer->setCustomerRentals(customer->getCustomerNrOfRentals() + 1);
			}
			
			pRentals[nrOfRentals] = new RentItem(customerID, mediaID);
			nrOfRentals++;

			saveRentalToFile(mediaID, customerID);

			cout << "Succesfully rented" << endl;
			mediaHandler.getInfoAboutMedia(mediaID);
			cout << "To " << customer->getFirstname() << " " << customer->getSurname() << " ID:" << customerID << endl;
			
			return true;

		} else {
			cout << "ERROR: Customer " << customerID << " does not exist in the system." << endl;
			return false;
		}

	} else {
		cout << "ERROR: Media with ID:" << mediaID << " is already rented or does not exist." << endl;
		return false;
	}
	return false;
}

bool MediaStore::returnRental(int mediaID)
{
	for (int i = 0; i < nrOfRentals; i++)
	{
		if (pRentals[i]->getRentedMediaID() == mediaID)
		{
			// get the ID for the customer that has rented the obj.
			int customerIDTemp = pRentals[i]->getRentedCustomerID();

			// Remove the rental.
			delete pRentals[i];
			pRentals[i] = pRentals[nrOfRentals - 1];
			pRentals[nrOfRentals - 1] = nullptr;
			nrOfRentals--;
			
			//Decrement nrOfRentals on customer-obj.
			Customer* index = getCustomerIndex(customerIDTemp);
			index->setCustomerRentals(index->getCustomerNrOfRentals() - 1);
			
			//remove the rental from our file.
			removeRentalFromFile(mediaID);

			//Shrink array if condition is true;
			if (nrOfRentals < rentalCapacity / 2)
			{
				shrinkArray();
			}

			return true;
		}

	}
		cout << "ERROR: Can't return rental, it does not exist..." << endl;
		return false;
}

void MediaStore::saveRentalToFile(int mediaID, int customerID)
{
	ofstream fileHandler(rentalSearchPath, ios::app);
	if (fileHandler.is_open())
	{
		fileHandler << mediaID << ";" << customerID << ";" << endl;
		fileHandler.close();
	}
	else {
		cout << "Could not open the rental.txt file... Make sure it exists in 'data' folder." << endl;
	}

}

void MediaStore::removeRentalFromFile(int mediaID)
{
	ifstream inReader(rentalSearchPath);
	ofstream outReader("data/rentalsTemp.txt");

	string line;
	bool removedLine = false;

	if (inReader.is_open() && outReader.is_open())
	{
		while (getline(inReader, line))
		{
			stringstream ss;
			ss << line;

			string idFinder;
			getline(ss, idFinder, ';');

			int mediaIDFromFile = stoi(idFinder);

			if (mediaIDFromFile == mediaID)
			{
				removedLine = true;
				continue; // skippar att skriva denna rad till temp / Den rad som matcher ID vill vi continue för att "radera".
			}

			outReader << line << endl;
		}
		inReader.close();
		outReader.close();

		if (removedLine)
		{
			remove("data/rentals.txt");
			if (rename("data/rentalsTemp.txt", "data/rentals.txt") != 0)
			{
				cout << "ERROR: Could not rename rental file..." << endl;
			}
		}
		else {
			remove("data/rentalsTemp.txt");
		}
	}
	else {
		cout << "Could not open the rental.txt file... Make sure it exists in 'data' folder." << endl;
	}
}

void MediaStore::listAllActiveRentals() const
{
	for (int i = 0; i < nrOfRentals; i++)
	{
		int mediaID = pRentals[i]->getRentedMediaID();
		int customerID = pRentals[i]->getRentedCustomerID();
		
		cout << "MediaID: " << mediaID << " -- customerID: " << customerID << endl;
	}
}

void MediaStore::loadAllRentalsFromFile()
{
	string line;

	ifstream inreader;
	inreader.open("data/rentals.txt");


	if (inreader.is_open())
	{
		while (getline(inreader, line))
		{
			stringstream ss(line);
			string temp;

			getline(ss, temp, ';');
			int mediaID = stoi(temp);

			getline(ss, temp);
			int customerID = stoi(temp);

			createRentalFromFile(mediaID, customerID);
		}
	}
	else {
		cout << "Could not open the rentals.txt file... Make sure it exists in 'data' folder." << endl;
		return;
	}
}

void MediaStore::saveCustomerToFile(Customer* newCustomer)
{
	ofstream fileHandler(customerSearchPath, ios::app);
	if (fileHandler.is_open())
	{
		fileHandler << newCustomer->getCustomerID() << ";" << newCustomer->getFirstname() << ";" << newCustomer->getSurname() << ";"
			<< newCustomer->getAge() << ";" << endl;

		fileHandler.close();
	}
	else {
		cout << "Could not open the customer.txt file... Make sure it exists in 'data' folder." << endl;
	}

}


void MediaStore::removeCustomerFromFile(int customerID)
{
	ifstream inReader(customerSearchPath);
	ofstream outReader("data/customersTemp.txt");

	string line;
	bool removedLine = false;

	if (inReader.is_open() && outReader.is_open())
	{
		while (getline(inReader, line))
		{
			stringstream ss;
			ss << line;

			string idFinder;
			getline(ss, idFinder, ';');

			int customerIDFromFile = stoi(idFinder);

			if (customerIDFromFile == customerID)
			{
				removedLine = true;
				continue; // skippar att skriva denna rad till temp / Den rad som matcher ID vill vi continue för att "radera".
			}

			outReader << line << endl;
		}
		inReader.close();
		outReader.close();

		if (removedLine)
		{
			remove(customerSearchPath.c_str());
			if (rename("data/customersTemp.txt", customerSearchPath.c_str()) != 0)
			{
				cout << "ERROR: Could not rename rental files... " << endl;
			}
		}
		else {
			remove("data/customersTemp.txt");
		}
	}
	else {
		cout << "Could not open the customer.txt file... Make sure it exists in 'data' folder." << endl; // TODO: FIXA PILAR UML
	}
}


void MediaStore::loadAllCustomersFromFile()
{
	string line;

	ifstream inreader;
	inreader.open(customerSearchPath);

	if (inreader.is_open())
	{
		while (getline(inreader, line))
		{
			stringstream ss(line);
			string temp;

			getline(ss, temp, ';');
			int customerID = stoi(temp);

			getline(ss, temp, ';');
			string firstName = temp;

			getline(ss, temp, ';');
			string surname = temp;

			getline(ss, temp, ';');
			int age = stoi(temp);

			createCustomerFromFile(firstName, surname, age, customerID);
		}
	}
	else {
		cout << "Could not open the customer.txt file... Make sure it exists in 'data' folder." << endl;
		return;
	}
}

void MediaStore::saveMediaToFile(Media* newMedia)
{
	string mediaType = "";

	ofstream fileHandler(mediaSearchPath, ios::app);
	if (fileHandler.is_open())
	{
		if (Book* temp = dynamic_cast<Book*>(newMedia))
		{
			mediaType = "Book";
			fileHandler << mediaType << ";"
				<< temp->getMediaID() << ";"
				<< temp->getTitle() << ";" 
				<< temp->getAuthor() << ";"
				<< temp->getGenre() << ";"
				<< temp->getNrOfPages() << ";" 
				<< endl;
		}
		else if (Movie* temp = dynamic_cast<Movie*>(newMedia))
		{
			mediaType = "Movie";
			fileHandler << mediaType << ";"
				<< temp->getMediaID() << ";"
				<< temp->getTitle() << ";" 
				<< temp->getDirector() << ";"
				<< temp->getGenre() << ";" 
				<< temp->getPlayTime() << ";"
				<< endl;
		}
		else if (AudioBook* temp = dynamic_cast<AudioBook*>(newMedia))
		{
			mediaType = "Audiobook";
			fileHandler << mediaType << ";"
				<< temp->getMediaID() << ";"
				<< temp->getTitle() << ";"
				<< temp->getAuthor() << ";"
				<< temp->getGenre() << ";"
				<< temp->getPlayTime() << ";"
				<< endl;
		}

		fileHandler.close();
	}
	else {
		cout << "Could not open the media.txt file... Make sure it exists in 'data' folder." << endl;
	}
}

void MediaStore::removeMediaFromFile(int mediaID)
{
	ifstream inReader(mediaSearchPath);
	ofstream outReader("data/mediaTEMP.txt");

	string line;
	bool removedLine = false;

	if (inReader.is_open() && outReader.is_open())
	{
		while (getline(inReader, line))
		{
			stringstream ss;
			ss << line;

			string idFinder;
			getline(ss, idFinder, ';'); // Ignore the first data in line (mediaType)

			getline(ss, idFinder, ';'); // This is what we want.
			int mediaIDFromFile = stoi(idFinder);

			if (mediaIDFromFile == mediaID)
			{
				removedLine = true;
				continue; // Here is where we skip the line that we want to remove.
			}

			outReader << line << endl;
		}
		inReader.close();
		outReader.close();

		if (removedLine)
		{
			remove(mediaSearchPath.c_str());
			if (rename("data/mediaTEMP.txt", mediaSearchPath.c_str()) != 0)
			{
				cout << "ERROR: Could not rename rental file... contact admin" << endl;
			}
		}
		else {
			remove("data/mediaTEMP.txt");
		}
	}
	else {
		cout << "Could not open the rental.txt file... Make sure it exists in 'data' folder." << endl;
	}
}

void MediaStore::loadAllMediaFromFile()
{
	string line;

	ifstream inreader;
	inreader.open(mediaSearchPath);

	if (inreader.is_open())
	{
		while (getline(inreader, line))
		{
			stringstream ss(line);
			string temp;

			getline(ss, temp, ';');
			string mediaType = temp;

			getline(ss, temp, ';');
			int mediaID = stoi(temp);

			getline(ss, temp, ';');
			string title = temp;

			getline(ss, temp, ';');
			string person = temp;

			getline(ss, temp, ';');
			string genre = temp;

			getline(ss, temp, ';');
			int length = stoi(temp);

			restoreMediaFromFile(mediaType, title, person, genre, length, mediaID);
		}
	}
	else {
		cout << "Could not open the media.txt file... Make sure it exists in 'data' folder." << endl;
		return;
	}
}


void MediaStore::createCustomerFromFile(string firstName, string surname, int age, int customerID)
{
	if (getCustomerExists(customerID))
	{
		return;
	}
	Customer* newCustomer = new Customer(firstName, surname, age, customerID);
	CustomerVector.push_back(newCustomer);
}

void MediaStore::createRentalFromFile(int mediaID, int customerID)
{
	if (!getMediaAvailability(mediaID)) {
		return;
	}
	if (!getCustomerExists(customerID)) {
		return;
	}
	if (nrOfRentals >= rentalCapacity) {
		expandArray();
	}

	pRentals[nrOfRentals] = new RentItem(customerID, mediaID);
	nrOfRentals++;

	Customer* customer = getCustomerIndex(customerID);
	customer->setCustomerRentals(customer->getCustomerNrOfRentals() + 1);
}


void MediaStore::restoreMediaFromFile(string mediaType, string title, string person, string genre, int length, int mediaID)
{
	Media* loadedMedia = nullptr;

	if (mediaType == "Movie")
	{
		loadedMedia = new Movie(title, person, genre, length, mediaID);
	}
	else if (mediaType == "Book")
	{
		loadedMedia = new Book(title, person, genre, length, mediaID);
	}
	else if (mediaType == "Audiobook")
	{
		loadedMedia = new AudioBook(title, person, genre, length, mediaID);
	}

	if (!mediaHandler.addLoadedMedia(loadedMedia))
	{
		delete loadedMedia;
		cout << "ERROR: Failed to restore the media with ID: " << mediaID << endl;
	}
}


void MediaStore::expandArray()
{
	RentItem** pTemp = nullptr;
	pTemp = new RentItem * [rentalCapacity * 2]{};

	for (int i = 0; i < nrOfRentals; i++)
	{
		pTemp[i] = pRentals[i];
	}
	delete[] pRentals;
	pRentals = pTemp;
	this->rentalCapacity *= 2;
}

void MediaStore::shrinkArray()
{
	if (rentalCapacity <= 1)
	{
		return;
	}

	int tempCapacity = rentalCapacity / 2;

	if (nrOfRentals > tempCapacity)
	{
		return;
	}

	RentItem** pTemp = new RentItem * [tempCapacity]{};
	for (int i = 0; i < nrOfRentals; i++)
	{
		pTemp[i] = pRentals[i];
	}

	delete[] pRentals;
	pRentals = pTemp;
	rentalCapacity = tempCapacity;
}
