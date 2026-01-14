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


	storeHandler storeApp;
	storeApp.run();

	return 0;
}