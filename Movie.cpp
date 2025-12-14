#include "Movie.h"

Movie::Movie(string title, string director, string genre, int playTime, int mediaID) : Media(title, genre, mediaID)
{
    this->playTime = playTime;
    this->director = director;
}

Movie::Movie() : Media()
{
    this->playTime = 0;
    this->director = "Unknown director";
}

Movie::~Movie()
{
}

void Movie::setPlayTime(int playTime)
{
    this->playTime = playTime;
}

void Movie::setDirector(string director)
{
    this->director = director;
}

int Movie::getPlayTime() const
{
    return this->playTime;
}

string Movie::getDirector() const
{
    return this->director;
}

string Movie::toString() const
{
    stringstream ss;
    ss << this->getTitle() << " director:" << this->director << " genre:" << this->getGenre() << " " <<
        this->getPlayTime() << "min ID:" << this->getMediaID() << " rented? " << this->getRentedStatus() << endl;;


    return ss.str();
}
