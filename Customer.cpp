#include "Customer.h"
using namespace std;

Customer::Customer(string firstName, string surname, int age)
{
	this->firstName = firstName;
	this->surname = surname;
	this->age = age;
	this->customerID = 10;
	this->customerNrOfRentals = 0;
}

Customer::~Customer()
{
}

string Customer::getFirstName() const
{
	return this->firstName;
}

string Customer::getSurname() const
{
	return this->surname;
}

int Customer::getAge() const
{
	return this->age;
}

int Customer::getCustomerID() const
{
	return this->customerID;
}

int Customer::getNrOfRentals() const
{
	return this->customerNrOfRentals;
}

string Customer::customerToString() const
{
	stringstream ss;
	ss << this->firstName << " " << this->surname << " " << this->age <<
		" ID:" << this->customerID << " Rentals:" << this->customerNrOfRentals << endl;

	return ss.str();
}
