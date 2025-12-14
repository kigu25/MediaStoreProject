# pragma once
# include "MediaHandler.h"
# include <fstream>
# include <string>

using namespace std;

class RentItem {

public:

	RentItem();
	~RentItem();

	bool requestRental(MediaHandler& handler, int mediaID, int customerID);
	bool returnRental(MediaHandler& handler, int mediaID);

	bool isMediaAvaliable(MediaHandler& handler, int mediaID) const;
	
	void saveRentalToFile(int mediaID);
	void removeRentalFromFile(int mediaID);
	void currentRentedMediaFromFile();


private:
	string searchPath;
};