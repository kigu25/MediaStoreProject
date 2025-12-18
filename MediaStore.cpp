#include "MediaStore.h"

using namespace std;

MediaStore::MediaStore()
{
	this->rentalCapacity = 10;
	this->nrOfRentals = 0;
	this->searchPath = "Data/rentals.txt";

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

bool MediaStore::addCustomer(Customer* newCustomer)
{
	if (newCustomer != nullptr)
	{
		CustomerVector.push_back(newCustomer);
		return true;
	}
	
	return false;
}

bool MediaStore::removeCustomer(int customerID)
{
	for (int i = 0; i < CustomerVector.size(); i++)
	{
		if (CustomerVector[i]->getCustomerID() == customerID)
		{
			delete CustomerVector[i];
			CustomerVector.erase(CustomerVector.begin() + 1);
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

bool MediaStore::getMediaAvailability(MediaHandler& handler, int mediaID)
{
	if (!handler.mediaExists(mediaID))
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

bool MediaStore::createRental(MediaHandler& handler, int mediaID, int customerID)
{
	return false;
}

bool MediaStore::returnRental(MediaHandler& handler, int mediaID)
{
	return false;
}

void MediaStore::saveRentalToFile(int mediaID, int customerID)
{
}

void MediaStore::removeRentalFromFile(int mediaID, int customerID)
{
}

void MediaStore::getAllRentalsFromFile() const
{
}
