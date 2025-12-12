#include "Movie.h"
#include "Book.h"
#include "AudioBook.h"
#include <iostream>


int main() {


	Media* movie1 = new Movie("Batman arkham", "Sefton Hill", "Action", 122, 1);
	Media* Book1 = new Book("The Pragmatic Programmer", "Andrew Hunt & David Thomas", "Programming", 352, 101);
	Media* AudioBook1 = new AudioBook("Clean Code", "Robert C. Martin", "Programming", 780, 202);

	cout << movie1->toString();
	cout << Book1->toString();
	cout << AudioBook1->toString();


	return 0;
}