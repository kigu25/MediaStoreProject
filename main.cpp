#include "Movie.h"
#include "Book.h"
#include "AudioBook.h"
#include "MediaHandler.h"
#include "RentItem.h"
#include "Customer.h"
#include <iostream>


int main() {
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
	srand(time(NULL)); // Seeding for the random-function




	MediaHandler handler1(20);


	handler1.addMedia(new AudioBook("Clean Code", "Robert C. Martin", "Programming", 780, 123));
	handler1.addMedia(new AudioBook("Clean Code", "Robert C. Martin", "Programming", 780, 133));
	handler1.addMedia(new AudioBook("Clean Code", "Robert C. Martin", "Programming", 780, 133));
	handler1.addMedia(new AudioBook("Clean Code", "Robert C. Martin", "Programming", 780, 133));
	handler1.addMedia(new AudioBook("Clean Code", "Robert C. Martin", "Programming", 780, 133));
	handler1.addMedia(new AudioBook("Clean Code", "Robert C. Martin", "Programming", 780, 133));
	handler1.addMedia(new AudioBook("Clean Code", "Robert C. Martin", "Programming", 780, 133));
	Customer customer1("Kim", "Gustafsson", 23);

	RentItem test;
	test.saveRentalToFile(223);
	cout << customer1.customerToString();


	return 0;
}