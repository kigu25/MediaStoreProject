#pragma once
#include <string>
#include "Customer.h"
#include <vector>
#include "RentItem.h"
#include "MediaHandler.h"


class MediaStore {

public:

	MediaStore();
	~MediaStore();

	bool addCustomer(Customer* newCustomer);
	bool removeCustomer(int customerID);
	void getAllCustomers() const;
	bool getCustomerExists(int customerID) const;
	Customer* getCustomerAtIndex(int customerID) const;
	void getInfoAboutCustomer(int customerID) const;


	bool getMediaAvailability(MediaHandler& handler, int mediaID);
	
	bool createRental(MediaHandler& handler, int mediaID, int customerID);
	bool returnRental(MediaHandler& handler, int mediaID);

	void saveRentalToFile(int mediaID, int customerID); 
	void removeRentalFromFile(int mediaID, int customerID);
	void getAllRentalsFromFile() const;



private:

	int rentalCapacity;
	int nrOfRentals;
	string searchPath;

	vector<Customer*> CustomerVector;
	RentItem** pRentals = nullptr;

	void expandArray();
	void shrinkArray();




};
