#include "Movie.h"
#include "Book.h"
#include "AudioBook.h"
#include "Customer.h"
#include "MediaHandler.h"
#include "MediaStore.h"
#include "storeHandler.h"
#include <iostream>


int main() {
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF); // MemoryLeak flag.
	srand(time(NULL)); // Seeding for the random-function


	MediaHandler handler1;
	MediaStore store1(handler1);
	storeHandler storeHandler(store1);


	store1.loadAllMediaFromFile(); //TODO: Just nu läser vi in media-obj OCH sparar samma objekt på nytt i txt filen. Måste fixas.
	store1.loadAllCustomersFromFile();
	store1.loadAllRentalsFromFile();
	storeHandler.storeLoop();


	return 0;
}