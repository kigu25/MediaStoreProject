#pragma once

#include "Media.h"
using namespace std;

class Movie : public Media{

public:

	Movie(string title, string director, string genre, int playTime, int mediaID = 0);
	Movie();
	~Movie();

	void setPlayTime(int playTime);
	void setDirector(string director);

	int getPlayTime() const;
	string getDirector() const;

	string toString() const override;


private:

	int playTime;
	string director;


};

