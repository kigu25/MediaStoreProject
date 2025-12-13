#pragma once
#include "Media.h"

class Book : public Media {

public:

	Book(string title, string author, string genre, int nrOfPages, int mediaID = 0);
	Book();
	~Book();

	void setAuthor(string author);
	void setNrOfPage(int nrOfPages);

	string getAuthor() const;
	int getNrOfPages() const;

	string toString() const override;

private:

	string author;
	int nrOfPages;

};
