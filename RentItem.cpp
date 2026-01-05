#include "RentItem.h"
using namespace std;

RentItem::RentItem(int customerID, int mediaID)
{
	this->customerID = customerID;
	this->mediaID = mediaID;
}

RentItem::~RentItem()
{
}

int RentItem::getRentedMediaID() const
{
	return this->mediaID;
}

int RentItem::getRentedCustomerID() const
{
	return this->customerID;
}
