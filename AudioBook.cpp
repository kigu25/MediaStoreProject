#include "AudioBook.h"

AudioBook::AudioBook(string title, string author, string genre, int playTime, int mediaID) : Media(title, genre, mediaID) 
{
	this->author = author;
	this->playTime = playTime;

}

AudioBook::AudioBook() : Media() 
{
	this->author = "Unknown author";
	this->playTime = 0;
}

AudioBook::~AudioBook() 
{
}

void AudioBook::setPlayTime(int playTime) 
{
	this->playTime = playTime;
}

void AudioBook::setAuthor(string author) 
{
	this->author = author;
}

int AudioBook::getPlayTime() const
{
	return this->playTime;
}

string AudioBook::getAuthor() const 
{
	return this->author;
}

string AudioBook::toString() const {
	stringstream ss;
	ss << this->getTitle() << " Author:" << this->author << " genre:" << this->getGenre() << 
		" playtime:" << this->getPlayTime() << "min ID:" <<
		this->getMediaID() << " rented? "<< this->getRentedStatus() << endl;

	return ss.str();
}