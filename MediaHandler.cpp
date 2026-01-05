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
	for (int i = 0; i < mediaVector.size(); i++)
	{
		if (mediaVector[i]->getMediaID() == ID)
		{
			return true;
		}
	}
	return false;
}

bool MediaHandler::addNewMedia(Media* newMedia)
{
	if (newMedia == nullptr) // Fail-safe to not add nullptrs.
	{
		return false;
	}
	newMedia->setMediaID(generateMediaID());
	mediaVector.push_back(newMedia);
	return true;
}

bool MediaHandler::addLoadedMedia(Media* loadedMedia)
{
	if (loadedMedia == nullptr) // Fail-safe
	{
		return false;
	}
	if (mediaExists(loadedMedia->getMediaID()) || loadedMedia->getMediaID() == 0)
	{
		return false;
	}
	mediaVector.push_back(loadedMedia);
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

int MediaHandler::generateMediaID()
{
	int ID;
	do
	{
		ID = rand() % 100000 + 1;
	} while (mediaExists(ID));

	return ID;
}

void MediaHandler::getAllMedia() const
{
	for (int i = 0; i < mediaVector.size(); i++)
	{
		cout << mediaVector[i]->toString() << '\n' << endl;
	}
}

void MediaHandler::getInfoAboutMedia(int ID) const
{
	int index = getIndexForMediaID(ID);
	cout << mediaVector[index]->toString() << endl;
}
