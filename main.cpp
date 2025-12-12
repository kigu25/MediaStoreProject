#include "Movie.h"
#include <iostream>


int main() {


	Media* movie1 = new Movie("Batman arkham", "Sefton Hill", "Action", 122, 1);

	cout << movie1->toString();

	return 0;
}