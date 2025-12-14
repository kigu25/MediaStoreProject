#pragma once
#include "MediaHandler.h"

using namespace std;

class RentItem {

public:

	RentItem();
	~RentItem();

	bool isMediaAvaliable(MediaHandler& handler, int mediaID) const;

	bool requestMediaRental(MediaHandler& handler, int mediaID);
	bool returnRental(MediaHandler& handler, int mediaID);
	
	void saveRentalToFile(int mediaID);
	void removeRentalFromFile(int mediaID);
	void currentRentedMediaFromFile();


private:
};