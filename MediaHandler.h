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

	bool addMedia(Media* newMedia);
	bool removeMedia(int mediaID);
	int generateMediaID();
	int getHighestIDFromFile() const;


	void getAllMedia() const;
	void getInfoAboutMedia(int ID) const;

private:

	int nrOfMedia;
	

	vector<Media*> mediaVector;
};