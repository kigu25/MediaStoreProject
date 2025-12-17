#include "Movie.h"
#include "Book.h"
#include "AudioBook.h"
#include "Customer.h"
#include "MediaHandler.h"
#include <iostream>


int main() {
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF); // MemoryLeak flag.
	srand(time(NULL)); // Seeding for the random-function


	MediaHandler handler1;

	handler1.addMedia(new Movie("Batman", "Test", "action", 125, 2));
	handler1.addMedia(new Movie("Batman", "Test", "action", 125, 2));
	handler1.addMedia(new Movie("Batman", "Test", "action", 125));
	handler1.addMedia(new Movie("Batman", "Test", "action", 125));
	handler1.addMedia(new Movie("Batman", "Test", "action", 125));
	handler1.addMedia(new Movie("Batman", "Test", "action", 125));
	handler1.addMedia(new Movie("Batman", "Test", "action", 125, 66));
	handler1.addMedia(new Movie("Batman", "Test", "action", 125));
	handler1.addMedia(new Movie("Batman", "Test", "action", 125));
	handler1.addMedia(new Movie("Batman", "Test", "action", 125));
	handler1.addMedia(new Movie("Batman", "Test", "action", 125));
	

	return 0;
}