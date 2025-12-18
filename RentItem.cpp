#include "RentItem.h"
using namespace std;

RentItem::RentItem(int customerID, int mediaID)
{
	this->customerID = customerID;
	this->mediaID = mediaID;
	this->rentalID = 0;
}

RentItem::~RentItem()
{
}

int RentItem::getRentedMediaID() const
{
	return this->mediaID;
}
