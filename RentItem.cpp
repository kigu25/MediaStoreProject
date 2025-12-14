#include "RentItem.h"

RentItem::RentItem()
{

}

RentItem::~RentItem()
{

}

bool RentItem::isMediaAvaliable(MediaHandler& handler, int mediaID) const // Loop over array of rented objekts and check if mediaID is in there. 
{
    return true;
}

bool RentItem::requestMediaRental(MediaHandler& handler, int mediaID)
{
    return false;
}

bool RentItem::returnRental(MediaHandler& handler, int mediaID)
{
    return false;
}

void RentItem::saveRentalToFile(int mediaID)
{
}

void RentItem::removeRentalFromFile(int mediaID)
{
}

void RentItem::currentRentedMediaFromFile()
{
}
