#pragma once
#include <string>



class RentItem {

public:

	RentItem(int customerID, int mediaID);
	~RentItem();

	int getRentedMediaID() const;
	int getRentedCustomerID() const;

private:

	int rentalID;
	int customerID;
	int mediaID;
};
