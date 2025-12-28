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

	handler1.addMedia(new Movie("Batman", "Test", "action", 125, 2));
	handler1.addMedia(new Movie("Batman", "Test", "action", 125, 2));
	handler1.addMedia(new Movie("Batman", "Test", "action", 125));
	handler1.addMedia(new Movie("Batman", "Test", "action", 125));
	handler1.addMedia(new Movie("Batman", "Test", "action", 125));
	handler1.addMedia(new Movie("Batman", "Test", "action", 125));
	handler1.addMedia(new Movie("Batman", "Test", "action", 125, 66));
	handler1.addMedia(new Movie("Batman", "Test", "action", 125));
	handler1.addMedia(new Movie("Batman", "Test", "action", 125, 77));
	handler1.addMedia(new Movie("Batman", "Test", "action", 125, 88));
	handler1.addMedia(new Movie("Batman", "Test", "action", 125));


	store1.addCustomer(new Customer("test1", "Tester1", 23, 5));
	store1.addCustomer(new Customer("TEST2", "Tester2", 23, 7));
	store1.addCustomer(new Customer("TEST3", "Tester3", 23, 9));
	store1.addCustomer(new Customer("TEST3", "Tester3", 23, 2));
	store1.addCustomer(new Customer("TEST3", "Tester3", 23, 1));


	
	store1.loadAllRentalsFromFile();
	storeHandler.storeLoop();
	
	
	
	

	return 0;
}