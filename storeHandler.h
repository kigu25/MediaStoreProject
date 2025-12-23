#pragma once
#include "MediaStore.h"


class storeHandler {

public:

	storeHandler(MediaStore& mediaStore, MediaHandler& mediaHandler);
	~storeHandler();
	void storeLoop();



private:

	int menuChoice;
	void showMenu();
	void menuChoiceHandler(int menuChoice);

	bool running;

	MediaStore& mediaStore;
	MediaHandler& mediaHandler;

};
