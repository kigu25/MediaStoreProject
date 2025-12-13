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
   // Seeding the time in main

    int randomNum = rand() % 300; 
    
    return randomNum;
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
    if (nrOfMedia > capacity)
    {
        expandArray();
    }
    newMedia->setMediaID(generateMediaID());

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
