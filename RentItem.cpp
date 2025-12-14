#include "RentItem.h"
#include <ctime>



RentItem::RentItem()
{
    this->searchPath = "data/rentals.txt";
}

RentItem::~RentItem()
{

}


bool RentItem::requestRental(MediaHandler& handler, int mediaID, int customerID)
{
    return false;
}

bool RentItem::returnRental(MediaHandler& handler, int mediaID)
{
    return false;
}

bool RentItem::isMediaAvaliable(MediaHandler& handler, int mediaID) const // Loop over array of rented objekts and check if mediaID is in there. 
{
    return false;
}


void RentItem::saveRentalToFile(int mediaID)
{

    time_t stamp = time(NULL);
    ofstream rentalFile;
    rentalFile.open(this->searchPath, ios::app);

    if (rentalFile.is_open())
    {

        
    }

    else {
        cout << "Could not open the textFile.";
    }

}

void RentItem::removeRentalFromFile(int mediaID)
{
}

void RentItem::currentRentedMediaFromFile()
{
}
