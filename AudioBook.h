#pragma once
#include "Media.h"

class AudioBook : public Media {

public:

	AudioBook(string title, string author, string genre, int playTime, int mediaID = 0);
	AudioBook();
	~AudioBook();

	void setPlayTime(int playTime);
	void setAuthor(string author);

	int getPlayTime() const;
	string getAuthor() const;

	string toString() const override;

private:

	int playTime;
	string author;


};
