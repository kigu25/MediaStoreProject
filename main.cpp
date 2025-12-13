#include "Movie.h"
#include "Book.h"
#include "AudioBook.h"
#include "MediaHandler.h"
#include <iostream>


int main() {
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
	srand(time(NULL)); // Seeding for the random-function




	MediaHandler handler1(20);

	cout << handler1.getCapacity() << endl;
	handler1.addMedia(new AudioBook("Clean Code", "Robert C. Martin", "Programming", 780, 99));
	handler1.addMedia(new AudioBook("Clean Code", "Robert C. Martin", "Programming", 780, 6));
	handler1.addMedia(new AudioBook("Clean Code", "Robert C. Martin", "Programming", 780));
	handler1.addMedia(new AudioBook("Clean Code", "Robert C. Martin", "Programming", 780));
	handler1.addMedia(new AudioBook("Clean Code", "Robert C. Martin", "Programming", 780));
	handler1.addMedia(new AudioBook("Clean Code", "Robert C. Martin", "Programming", 780));
	handler1.addMedia(new AudioBook("Clean Code", "Robert C. Martin", "Programming", 780));
	handler1.addMedia(new Movie("Batman", "chuuu", "Programming", 123));




	handler1.listAllMedia();

	return 0;
}