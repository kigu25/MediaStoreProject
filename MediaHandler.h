#pragma once
#include "Media.h"


class MediaHandler {

public:

	MediaHandler(int capacity);
	MediaHandler();
	~MediaHandler();

	void setCapacity(int capacity);
	int getCapacity() const;
	int getIndexForMedia(int mediaID) const;


	int generateMediaID();
	bool mediaExists(int mediaID) const;

	bool addMedia(Media* newMedia);
	bool removeMedia(int mediaID);

	void listAllMedia() const;
	string getInfoAboutMedia(int mediaID);

private:

	int nrOfMedia;
	int capacity;

	void expandArray();

	Media** pMedia = nullptr;

};