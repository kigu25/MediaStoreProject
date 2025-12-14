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
	int getNrOfMedia() const;

	int generateMediaID();
	bool mediaExists(int mediaID) const;
	

	bool addMedia(Media* newMedia);
	bool removeMedia(int mediaID);

	void listAllMedia() const;
	void getInfoAboutMedia(int mediaID) const;

private:

	int nrOfMedia;
	int capacity;

	void expandArray();
	void shrinkArray();

	Media** pMedia = nullptr;

};