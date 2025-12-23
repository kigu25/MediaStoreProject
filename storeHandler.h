#pragma once
#include "MediaStore.h"


class storeHandler {

public:

	storeHandler(MediaStore& mediaStore, MediaHandler& mediaHandler);
	~storeHandler();
	void storeLoop();



private:

	int menuChoice;
	void showMainMenu();
	void showCustomerMenu();
	void showMediaMenu();
	void showRentalMenu();
	void menuChoiceHandler(int menuChoice);


	void addCustomerCase();
	void removeCustomerCase();

	bool running;

	MediaStore& mediaStore;
	MediaHandler& mediaHandler;

};
