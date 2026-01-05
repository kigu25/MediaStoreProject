#include "Customer.h"

Customer::Customer(string firstName, string surname, int age, int customerID)
{
    this->firstName = firstName;
    this->surname = surname;
    this->age = age;
    this->customerID = customerID;
    this->customerRentals = 0;
}

Customer::~Customer()
{
}

void Customer::setCustomerID(int ID)
{
    this->customerID = ID;
}

void Customer::setCustomerRentals(int rentals)
{
    this->customerRentals = rentals;
}

string Customer::getFirstname() const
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

int Customer::getCustomerNrOfRentals() const
{
    return this->customerRentals;
}

string Customer::CustomerToString() const
{
    stringstream ss;
    ss << "ID:" << this->customerID << " " << this->firstName <<
        " " << this->surname << " age:" << this->age << " rentals:" << this->customerRentals << endl;

    return ss.str();
}
