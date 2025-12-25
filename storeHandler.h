#pragma once
#include "MediaStore.h"


class storeHandler {

public:

	storeHandler(MediaStore& mediaStore, MediaHandler& mediaHandler);
	~storeHandler();
	void storeLoop();



private:

	bool running;
	int menuChoice;
	void showMainMenu();
	void showCustomerMenu();
	void showMediaMenu();
	void showRentalMenu();
	void menuChoiceHandler(int menuChoice);
	

	void addCustomerCase();
	void removeCustomerCase();
	void createRentalCase();
	void returnRentalCase();


	void clearScreen();


	MediaStore& mediaStore;
	MediaHandler& mediaHandler;

};
