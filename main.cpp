#include "Movie.h"
#include "Book.h"
#include <iostream>


int main() {


	Media* movie1 = new Movie("Batman arkham", "Sefton Hill", "Action", 122, 1);
	Media* Book1 = new Book("The Pragmatic Programmer", "Andrew Hunt & David Thomas", "Programming", 352, 101);

	cout << movie1->toString();
	cout << Book1->toString();

	return 0;
}