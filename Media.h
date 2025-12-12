#pragma once
#include <string>
using namespace std;

class Media {

public:
	Media(string title, string genre, int mediaID = 0);
	Media();
	virtual ~Media();


	void setMediaID(int mediaID);
	void setTitle(string title);
	void setGenre(string genre);

	int getMediaID() const;
	string getTitle() const;
	string getGenre() const;

	virtual string toString() = 0;



private:

	string title;
	string genre;
	int mediaID;



};
