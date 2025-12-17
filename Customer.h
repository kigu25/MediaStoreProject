#pragma once
#include <string>
#include <sstream>
using namespace std;

class Customer {

public:

	Customer(string firstName, string surname, int age);
	~Customer();

	string getFirstName() const;
	string getSurname() const;
	int getAge() const;
	int getCustomerID() const;
	int getNrOfRentals() const;

	string customerToString() const;



private:
	string firstName;
	string surname;
	int age;
	int customerID;

	int customerNrOfRentals;
};
