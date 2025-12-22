# pragma once
# include <string>
# include <sstream>

using namespace std;

class Customer {

public:

	Customer(string firstName, string surname, int age, int customerID = 0);
	~Customer();

	void setCustomerID(int ID);
	void setCustomerRentals(int rentals);

	string getFirstname() const;
	string getSurname() const;
	int getAge() const;
	int getCustomerID() const;
	int getCustomerNrOfRentals() const;

	string CustomerToString() const;


private:

	string firstName;
	string surname;
	int age;
	int customerID;

	int customerRentals;


};
