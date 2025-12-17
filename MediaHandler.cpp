#include "MediaHandler.h"


MediaHandler::MediaHandler()
{
	this->nrOfMedia = 0;

	mediaVector.reserve(10);
}

MediaHandler::~MediaHandler()
{
	for (int i = 0; i < mediaVector.size(); i++)
	{
		delete mediaVector[i];
	}
	mediaVector.clear();
}


int MediaHandler::getIndexForMediaID(int ID) const
{
	for (int i = 0; i < mediaVector.size(); i++)
	{
		if (mediaVector[i]->getMediaID() == ID)
		{
			return i;
		}
	}
	return -1;
}

bool MediaHandler::mediaExists(int ID) const
{
	bool exists = getIndexForMediaID(ID);
	
	if (exists != -1)
	{
		return true;
	}
	return false;
}

bool MediaHandler::addMedia(Media* newMedia)
{
	if (newMedia == nullptr) // Fail-safe to not add nullptrs.
	{
		return false;
	}
	if (mediaExists(newMedia->getMediaID())) // Checking if the ID already exists.
	{
		return false;
	}

	mediaVector.push_back(newMedia);
	return true;
}

bool MediaHandler::removeMedia(int mediaID)
{
	for (int i = 0; i < mediaVector.size(); i++)
	{
		if (mediaVector[i]->getMediaID() == mediaID)
		{
			delete mediaVector[i];
			mediaVector.erase(mediaVector.begin() + i);
			return true;
		}
	}
	return false;
}

void MediaHandler::getAllMedia() const
{
	for (int i = 0; i < mediaVector.size(); i++)
	{
		cout << mediaVector[i]->toString() << endl;
	}
}

void MediaHandler::getInfoAboutMedia(int ID) const
{
	int index = getIndexForMediaID(ID);
	cout << mediaVector[index]->toString() << endl;
}
