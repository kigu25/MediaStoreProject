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
    bool canRent = false;
    if (handler.mediaExists(mediaID))
    {
        canRent = true;
    }
    if (! isMediaAvaliable(mediaID))
    {
        canRent = false;
    }
    if (canRent == true)
    {
        saveRentalToFile(mediaID); // TODO: add customerID as parameter
    }
 

    return canRent;
}

bool RentItem::returnRental(MediaHandler& handler, int mediaID)
{
    return false;
}

bool RentItem::isMediaAvaliable(int mediaID) const // Loop over array of rented objekts and check if mediaID is in there. 
{
    return false;
}


void RentItem::saveRentalToFile(int mediaID) // TODO: add customerID as arguemnt
{
    // function is going to be called from 'requestRental' and later on with cutomerID as paramter.
   
    time_t stamp = time(NULL);
    char buff[26];
    ctime_s(buff, sizeof buff, &stamp);

    ofstream rentalFile;
    rentalFile.open(this->searchPath, ios::app);

    if (rentalFile.is_open())
    {
        rentalFile << mediaID << " Time in sec:" << stamp << " Date:" << buff;
        cout << "Saved to file" << endl;
        rentalFile.close();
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
