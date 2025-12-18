#pragma once
#include <string>

using namespace std;

class RentItem {

public:

	RentItem(int customerID, int mediaID);
	~RentItem();


private:

	int rentalID;
	int customerID;
	int mediaID;
};
