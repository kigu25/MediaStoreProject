#pragma once
#include <string>
#include "Customer.h"
#include <vector>
#include "RentItem.h"
#include "MediaHandler.h"
#include <fstream>
#include "Book.h"
#include "Movie.h"
#include "AudioBook.h"



class MediaStore {

public:

	MediaStore(MediaHandler& mediaHandler);
	~MediaStore();

	bool addCustomer(string firstName, string surname, int age, int customerID);
	bool removeCustomer(int customerID);
	void getAllCustomers() const;
	bool getCustomerExists(int customerID) const;
	Customer* getCustomerIndex(int customerID) const;
	void getInfoAboutCustomer(int customerID) const;


	bool addMovie(const string& title, const string& director, const string& genre, int playTime, int mediaID);
	bool addBook(const string& title, const string& author, const string& genre, int nrOfPages, int mediaID);
	bool addAudioBook(const string& title, const string& author, const string& genre, int playTime, int mediaID);

	bool getMediaAvailability(int mediaID);
	void getAllMediaInStore();
	
	bool removeMediaFromHandler(int mediaID);
	
	bool createRental(int mediaID, int customerID);
	bool returnRental(int mediaID);

	void saveRentalToFile(int mediaID, int customerID); 
	void removeRentalFromFile(int mediaID);
	void getAllRentalsFromFile() const; //TODO: Används under test-fas. Ta bort för production
	void loadAllRentalsFromFile();

	void saveCustomerToFile(Customer* newCustomer);
	void removeCustomerFromFile(int customerID);
	void loadAllCustomersFromFile();

	void saveMediaToFile(Media* newMedia);
	void removeMediaFromFile(int mediaID);
	void loadAllMediaFromFile();
	


private:

	int rentalCapacity;
	int nrOfRentals;
	string rentalSearchPath;
	string customerSearchPath;
	string mediaSearchPath;

	vector<Customer*> CustomerVector;
	RentItem** pRentals = nullptr;

	MediaHandler& mediaHandler;

	void createCustomerFromFile(string firstName, string surname, int age, int customerID);
	void createRentalFromFile(int mediaID, int customerID);
	void restoreMediaFromFile(string mediaType, string title, string author, string genre, int lenght, int mediaID);
	void expandArray();
	void shrinkArray();
	
};
