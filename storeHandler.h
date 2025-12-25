#pragma once
#include "MediaStore.h"
#include "Movie.h"
#include "Book.h"
#include "AudioBook.h"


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
	void showAddMediaMenu();
	void showRentalMenu();
	void menuChoiceHandler(int menuChoice);
	

	void addCustomerCase();
	void removeCustomerCase();
	void createRentalCase();
	void returnRentalCase();

	void addMovie();
	void addBook();
	void addAudiobook();


	void clearScreen();


	MediaStore& mediaStore;
	MediaHandler& mediaHandler;

};
