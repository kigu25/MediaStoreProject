#include "Media.h"

Media::Media(string title, string genre, int mediaID)
{
    this->title = title;
    this->genre = genre;
    this->mediaID = mediaID;
    this->rentedStatus = false;
}

Media::Media()
{
    this->title = "Unknown title";
    this->genre = "Unknown genre";
    this->mediaID = 000;
    this->rentedStatus = false;
}

Media::~Media()
{
}

void Media::setMediaID(int mediaID)
{
    this->mediaID = mediaID;
}

void Media::setTitle(string title)
{
    this->title = title;
}

void Media::setGenre(string genre)
{
    this->genre = genre;
}

void Media::setRentedStatus(bool rentalStatus)
{
    this->rentedStatus = rentalStatus;
}

int Media::getMediaID() const
{
    return this->mediaID;
}

string Media::getTitle() const
{
    return this->title;
}

string Media::getGenre() const
{
    return this->genre;
}

bool Media::getRentedStatus() const
{
    return this->rentedStatus;
}
