#include "Movie.h"
#include "Book.h"
#include "AudioBook.h"
#include "Customer.h"
#include <iostream>


int main() {
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
	srand(time(NULL)); // Seeding for the random-function


	Movie movie1("hej", "test", "test Genre", 123, 2);
	cout << movie1.toString();

	Customer customer1("Kim", "Gustafsson", 23);
	cout << customer1.CustomerToString();

	customer1.setCustomerID(2);
	customer1.setCustomerRentals(4);

	cout << customer1.CustomerToString();


	return 0;
}