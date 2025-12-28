#pragma once
#include <string>
#include "Customer.h"
#include <vector>
#include "RentItem.h"
#include "MediaHandler.h"
#include <fstream>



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


	bool getMediaAvailability(int mediaID);
	void getAllMediaInStore();
	bool addMediaToHandler(Media* newMedia);
	bool removeMediaFromHandler(int mediaID);
	
	bool createRental(int mediaID, int customerID);
	bool returnRental(int mediaID);

	void saveRentalToFile(int mediaID, int customerID); 
	void removeRentalFromFile(int mediaID);
	void getAllRentalsFromFile() const;
	void loadAllRentalsFromFile();
	


private:

	int rentalCapacity;
	int nrOfRentals;
	string searchPath;

	vector<Customer*> CustomerVector;
	RentItem** pRentals = nullptr;

	MediaHandler& mediaHandler;


	void createRentalFromFile(int mediaID, int customerID);
	void expandArray();
	void shrinkArray();
	
};
