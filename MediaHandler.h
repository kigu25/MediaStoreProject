# pragma once
# include <string>
# include <sstream>
# include <vector>
# include "Media.h"

class MediaHandler {

public:

	MediaHandler();
	~MediaHandler();

	int getIndexForMediaID(int ID) const;
	bool mediaExists(int ID) const;

	bool addNewMedia(Media* newMedia);
	bool addLoadedMedia(Media* loadedMedia);
	bool removeMedia(int mediaID);
	int generateMediaID();

	void getAllMedia() const;
	void getInfoAboutMedia(int ID) const;

private:
	int nrOfMedia;
	vector<Media*> mediaVector;
};