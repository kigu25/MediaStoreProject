#pragma once
#include <string>
#include <sstream>
#include <iostream>
using namespace std;

class Media {

public:
	Media(string title, string genre, int mediaID = 0);
	Media();
	virtual ~Media();


	void setMediaID(int mediaID);
	void setTitle(string title);
	void setGenre(string genre);
	void setRentedStatus(bool rentalStatus);

	int getMediaID() const;
	string getTitle() const;
	string getGenre() const;
	bool getRentedStatus() const;

	virtual string toString() const = 0;



private:

	string title;
	string genre;
	int mediaID;
	bool rentedStatus;



};
