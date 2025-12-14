#include "Book.h"

Book::Book(string title, string author, string genre, int nrOfPages, int mediaID) : Media(title, genre, mediaID)
{
    this->author = author;
    this->nrOfPages = nrOfPages;
}

Book::Book() : Media()
{
    this->author = "Unknown author";
    this->nrOfPages = 0;
}

Book::~Book()
{
}

void Book::setAuthor(string author)
{
    this->author = author;
}

void Book::setNrOfPage(int nrOfPages)
{
    this->nrOfPages = nrOfPages;
}

string Book::getAuthor() const
{
    return this->author;
}

int Book::getNrOfPages() const
{
    return this->nrOfPages;
}

string Book::toString() const
{
    stringstream ss;
    ss << this->getTitle() << " author:" << this->author << " genre:" << this->getGenre() << 
        " pages:" << this->nrOfPages << " ID:" << this->getMediaID() << " rented? " << this->getRentedStatus() << endl;

    return ss.str();
}
