#include "MediaHandler.h"

MediaHandler::MediaHandler(int capacity)
{
    this->capacity = capacity;
    this->nrOfMedia = 0;
    pMedia = new Media * [capacity] {};
}

MediaHandler::MediaHandler()
{
    this->capacity = 10;
    this->nrOfMedia = 0;
    pMedia = new Media * [capacity] {};
}

MediaHandler::~MediaHandler()
{
    for (int i = 0; i < nrOfMedia; i++)
    {
        delete pMedia[i];
    }
    delete[] pMedia;
}

void MediaHandler::setCapacity(int capacity)
{
    this->capacity = capacity;
}

int MediaHandler::getCapacity() const
{
    return this->capacity;
}

int MediaHandler::getIndexForMedia(int mediaID) const
{
    for (int i = 0; i < nrOfMedia; i++)
    {
        if (pMedia[i] != nullptr && pMedia[i]->getMediaID() == mediaID)
        {
            return i;
        } 
    }
    return -1;
}

int MediaHandler::getNrOfMedia() const
{
    return this->nrOfMedia;
}

int MediaHandler::generateMediaID()
{
   // Seeding is handled in main

    int randomNum = rand() % 300; 
    
    return randomNum+1;
}

bool MediaHandler::mediaExists(int mediaID) const
{
    for (int i = 0; i < nrOfMedia; i++)
    {
        if (pMedia[i]->getMediaID() == mediaID)
        {
            return true;
        }
    }
    return false;
}


bool MediaHandler::addMedia(Media* newMedia)
{
    if (nrOfMedia > capacity) // Checking if we need to expand array.
    {
        expandArray();
    }
    if (mediaExists(newMedia->getMediaID()) == true || // Checking if ID exists & if ID was not set on object.
        newMedia->getMediaID() == 0) 
    {
        int newID = generateMediaID();
        while (mediaExists(newID) == true)
        {
            newID = generateMediaID();
        }
        newMedia->setMediaID(newID);
    }

    pMedia[nrOfMedia] = newMedia;
    this->nrOfMedia += 1;
    return true;
}

bool MediaHandler::removeMedia(int mediaID)
{
    int index = getIndexForMedia(mediaID);

    if (index >= 0)
    {   
        swap(pMedia[index], pMedia[nrOfMedia - 1]);
        delete pMedia[nrOfMedia-1];
        pMedia[nrOfMedia - 1] = nullptr;

        this->nrOfMedia -= 1;

        if (capacity / 2 > nrOfMedia) // Checking if we can shrink array to save memory.
        {
            shrinkArray();
        }

        return true;
    }

    return false;
}

void MediaHandler::listAllMedia() const
{
    for (int i = 0; i < nrOfMedia; i++)
    {
        cout << pMedia[i]->toString();
    }
}

void MediaHandler::getInfoAboutMedia(int mediaID) const
{
   int index = getIndexForMedia(mediaID);
   if (index >= 0 )
   {
       cout << pMedia[index]->toString();
   }
}

void MediaHandler::expandArray()
{
    Media** temp = nullptr;
    temp = new Media * [capacity * 2] {};

    for (int i = 0; i < nrOfMedia; i++)
    {
        temp[i] = pMedia[i];
    }
    delete[] pMedia;
    pMedia = temp;
    this->capacity *= 2;
}

void MediaHandler::shrinkArray()
{
    int tempCapacity = capacity / 2;
    if (tempCapacity < nrOfMedia) return; // we dont want to shrink array to less than nrOFMedia.
    if (tempCapacity < 1) tempCapacity = 1; // fail-securing
    
    //Shrinking the array to save memory
    Media** temp = nullptr;
    temp = new Media * [tempCapacity] {};
    for (int i = 0; i < nrOfMedia; i++)
    {
        temp[i] = pMedia[i];
    }
    delete[] pMedia;
    pMedia = temp;
    capacity = tempCapacity;
}
