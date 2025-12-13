#include "Movie.h"
#include "Book.h"
#include "AudioBook.h"
#include "MediaHandler.h"
#include <iostream>


int main() {
	srand(time(NULL)); // Seeding for the random-function

	Media* movie1 = new Movie("Batman arkham", "Sefton Hill", "Action", 122, 1);
	Media* Book1 = new Book("The Pragmatic Programmer", "Andrew Hunt & David Thomas", "Programming", 352, 101);
	Media* AudioBook2 = new AudioBook("Clean Code", "Robert C. Martin", "Programming", 780);
	Media* AudioBook3 = new AudioBook("Clean Code", "Robert C. Martin", "Programming", 780);
	Media* AudioBook4 = new AudioBook("Clean Code", "Robert C. Martin", "Programming", 780);
	Media* AudioBook5 = new AudioBook("Clean Code", "Robert C. Martin", "Programming", 780);
	Media* AudioBook6 = new AudioBook("Clean Code", "Robert C. Martin", "Programming", 780);
	Media* AudioBook7 = new AudioBook("Clean Code", "Robert C. Martin", "Programming", 780);
	Media* AudioBook8 = new AudioBook("Clean Code", "Robert C. Martin", "Programming", 780, 6);



	MediaHandler handler1(20);
	cout << handler1.getCapacity() << endl;
	handler1.addMedia(AudioBook2);
	handler1.addMedia(AudioBook3);
	handler1.addMedia(AudioBook4);
	handler1.addMedia(AudioBook5);
	handler1.addMedia(AudioBook6);
	handler1.addMedia(AudioBook7);
	handler1.addMedia(AudioBook8);


	cout << handler1.getCapacity() << endl;
	

	return 0;
}