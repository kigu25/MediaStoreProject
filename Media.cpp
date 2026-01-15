#include "Media.h"

Media::Media(string title, string genre, int mediaID) // 
{
    this->title = title;
    this->genre = genre;
    this->mediaID = mediaID;
}

Media::Media()
{
    this->title = "Unknown title";
    this->genre = "Unknown genre";
    this->mediaID = 000;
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
