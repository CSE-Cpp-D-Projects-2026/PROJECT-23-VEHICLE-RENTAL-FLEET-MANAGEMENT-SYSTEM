#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <set>
#include <map>
#include <queue>
#include <stack>
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <ctime>
#include <stdexcept>
#include <limits>

using namespace std;

const double Default_Late_Fee = 500.0;
const double Default_Damage_Charge = 1000.0;
const int Max_Seating_Capacity = 60;

enum class VehicleStatus
{
    available,
    rented,
    maintenance
};
enum class BookingStatus
{
    pending,
    confirmed,
    active,
    completed,
    cancelled
};
enum class MaintenanceStatus
{
    scheduled,
    inProgress,
    completed
};
enum class PaymentStatus
{
    unpaid,
    partiallyPaid,
    paid
};
struct Customerrecord
{
    int customerID;
    string name;
    string contactNumber;
    string email;
    string licenseNumber;
    string licenseExpiryDate;
};
struct Bookingrecord
{
    int bookingID;
    int customerID;
    int vehicleID;
    string pickupDateTime;
    string returnDateTime;
    string pickupLocation;
    double estimatedDistance;
    BookingStatus status;
};
struct Rentalrecord
{
    int rentalID;
    int bookingID;
    string handoverCondition;
    double handoverFuel;
    double handoverOdometer;
    string actualReturnDateTime;
    string returnCondition;
    double returnFuel;
    double returnOdometer;
};
struct Invoicerecord
{
    int invoiceID;
    int bookingID;
    double baseCharge,lateFee,damageCharge,extraCharge;
    double totalAmount,amountPaid ,balance;
    PaymentStatus paymentStatus;
};
struct Maintenancerecord
{
    int maintenanceID;
    int vehicleID;
    string maintenanceDate;
    double odometerLimit;
    string description;
    double maintenanceCost;
    MaintenanceStatus status;
};
class Vehicle
{
private:
    int vehicleID;
    string registrationNumber;
    string category;
    int seatingCapacity;
    double rentalRate;
    double odometer;
    VehicleStatus status;

public:
    Vehicle()
    {
        vehicleID = 0;
        registrationNumber = "";
        category = "";
        seatingCapacity = 0;
        rentalRate = 0;
        odometer = 0;
        status = VehicleStatus::available;
    }

    Vehicle(int id, string regNo, string type, int seats,double rate, double reading)
    {
        vehicleID = id;
        registrationNumber = regNo;
        category = type;
        seatingCapacity = seats;
        rentalRate = rate;
        odometer = reading;
        status = VehicleStatus::available;
    }
    int getVehicleID()
    {
        return vehicleID;
    }
    string getRegistrationNumber()
    {
        return registrationNumber;
    }
    string getCategory()
    {
        return category;
    }
    int getSeatingCapacity()
    {
        return seatingCapacity;
    }
    double getRentalRate()
    {
        return rentalRate;
    }
    double getOdometer()
    {
        return odometer;
    }
    VehicleStatus getStatus()
    {
        return status;
    }
    void setRegistrationNumber(string regNo)
    {
    registrationNumber = regNo;
    }
    void setRentalRate(double rate)
    {
        if (rate <= 0)
        {
            throw invalid_argument("Rental rate must be positive.");
        }
        rentalRate = rate;
    }
    void setOdometer(double reading)
    {
        if (reading < odometer)
        {
            throw invalid_argument("Odometer cannot decrease.");
        }

        odometer = reading;
    }
    void setStatus(VehicleStatus newStatus)
    {
        status = newStatus;
    }
    void displayVehicle()
    {
        cout << "Vehicle ID: " << vehicleID << endl;
        cout << "Registration: " << registrationNumber << endl;
        cout << "Category: " << category << endl;
        cout << "Seating Capacity: " << seatingCapacity << endl;
        cout << "Rental Rate: " << rentalRate << endl;
        cout << "Odometer: " << odometer << endl;
    }
};
class Customer
{
private:
    int customerID;
    string name,contactNumber,email;
    string licenseNumber,licenseExpiryDate;

public:
    Customer()
    {
        customerID = 0;
        name = "";
        contactNumber = "";
        email = "";
        licenseNumber = "";
        licenseExpiryDate = "";
    }
    Customer(int id, string customerName, string phone,string customerEmail, string license, string expiry)
    {
        customerID = id;
        name = customerName;
        contactNumber = phone;
        email = customerEmail;
        licenseNumber = license;
        licenseExpiryDate = expiry;
    }
    int getCustomerID() 
    {
        return customerID;
    }
    string getName() 
    {
        return name;
    }
    string getContactNumber()
    {
        return contactNumber;
    }
    string getEmail()
    {
        return email;
    }
    string getLicenseNumber()
    {
        return licenseNumber;
    }
    string getLicenseExpiryDate()
    {
        return licenseExpiryDate;
    }
    void updateContact(string phone, string customerEmail)
    {
        if (phone.empty() || customerEmail.empty())
        {
            throw invalid_argument("Contact details cannot be empty.");
        }
        contactNumber = phone;
        email = customerEmail;
    }
    void displayCustomer()
    {
        cout << "Customer ID: " << customerID << endl;
        cout << "Name: " << name << endl;
        cout << "Contact: " << contactNumber << endl;
        cout << "Email: " << email << endl;
        cout << "License Number: " << licenseNumber << endl;
        cout << "License Expiry: " << licenseExpiryDate << endl;
    }
};
class Booking
{
private:
    int bookingID,customerID,vehicleID;
    string pickupDateTime,returnDateTime,pickupLocation;
    double estimatedDistance;
    BookingStatus status;
public:
    Booking()
    {
        bookingID = 0;
        customerID = 0;
        vehicleID = 0;
        pickupDateTime = "";
        returnDateTime = "";
        pickupLocation = "";
        estimatedDistance = 0;
        status = BookingStatus::pending;
    }
    Booking(int bID, int cID, int vID, string pickup,string returnTime, string location, double distance)
    {
        bookingID = bID;
        customerID = cID;
        vehicleID = vID;
        pickupDateTime = pickup;
        returnDateTime = returnTime;
        pickupLocation = location;
        estimatedDistance = distance;
        status = BookingStatus::pending;
    }
    int getBookingID()
    {
        return bookingID;
    }
    int getCustomerID()
    {
        return customerID;
    }
    int getVehicleID()
    {
        return vehicleID;
    }
    string getPickupDateTime()
    {
        return pickupDateTime;
    }
    string getReturnDateTime()
    {
        return returnDateTime;
    }
    BookingStatus getStatus()
    {
        return status;
    }
    void setStatus(BookingStatus newStatus)
    {
        if (status == BookingStatus::completed ||
            status == BookingStatus::cancelled)
        {
            throw invalid_argument("Booking is already closed.");
        }
        status = newStatus;
    }
    string getPickupLocation()
    {
    return pickupLocation;
    }
    double getEstimatedDistance()
    {
    return estimatedDistance;
    }
    void displayBooking()
    {
        cout << "Booking ID: " << bookingID << endl;
        cout << "Customer ID: " << customerID << endl;
        cout << "Vehicle ID: " << vehicleID << endl;
        cout << "Pickup: " << pickupDateTime << endl;
        cout << "Return: " << returnDateTime << endl;
        cout << "Location: " << pickupLocation << endl;
        cout << "Estimated Distance: " << estimatedDistance << endl;
    }
};
class Rental
{
private:
    int rentalID,bookingID;
    string handoverCondition;
    double handoverFuel,handoverOdometer;
    string actualReturnDateTime;
    string returnCondition;
    double returnFuel,returnOdometer;
    bool handoverCompleted,returnCompleted;
public:
    Rental()
    {
        rentalID = 0;
        bookingID = 0;
        handoverCondition = "";
        handoverFuel = 0;
        handoverOdometer = 0;
        actualReturnDateTime = "";
        returnCondition = "";
        returnFuel = 0;
        returnOdometer = 0;
        handoverCompleted = false;
        returnCompleted = false;
    }
    Rental(int rID, int bID)
    {
        rentalID = rID;
        bookingID = bID;
        handoverCondition = "";
        handoverFuel = 0;
        handoverOdometer = 0;
        actualReturnDateTime = "";
        returnCondition = "";
        returnFuel = 0;
        returnOdometer = 0;
        handoverCompleted = false;
        returnCompleted = false;
    }
    int getRentalID()
    {
        return rentalID;
    }
    int getBookingID()
    {
        return bookingID;
    }
    string getActualReturnDateTime()
    {
    return actualReturnDateTime;
    }
    string getReturnCondition()
    {
    return returnCondition;
    }
    bool isHandoverCompleted()
    {
        return handoverCompleted;
    }
    bool isReturnCompleted()
    {
        return returnCompleted;
    }
    void recordHandover(string condition, double fuel, double odometer)
    {
        if (handoverCompleted)
        {
            throw invalid_argument("Handover already recorded.");
        }
        if (condition.empty() || fuel<0 || fuel>100 || odometer<0)
        {
            throw invalid_argument("Invalid handover details.");
        }
        handoverCondition = condition;
        handoverFuel = fuel;
        handoverOdometer = odometer;
        handoverCompleted = true;
    }
    void recordReturn(string dateTime, string condition,double fuel, double odometer)
    {
        if (!handoverCompleted || returnCompleted)
        {
            throw invalid_argument("Invalid return operation.");
        }
        if (dateTime.empty() || condition.empty() ||
            fuel < 0 || fuel > 100 || odometer < handoverOdometer)
        {
            throw invalid_argument("Invalid return details.");
        }
        actualReturnDateTime = dateTime;
        returnCondition = condition;
        returnFuel = fuel;
        returnOdometer = odometer;
        returnCompleted = true;
    }
    string getHandoverCondition()
{
    return handoverCondition;
}

double getHandoverFuel()
{
    return handoverFuel;
}

double getHandoverOdometer()
{
    return handoverOdometer;
}


    double getReturnFuel()
    {
    return returnFuel;
    }

    double getReturnOdometer()
    {
    return returnOdometer;
    }
    void displayRental()
    {
        cout << "Rental ID: " << rentalID << endl;
        cout << "Booking ID: " << bookingID << endl;
        cout << "Handover Condition: " << handoverCondition << endl;
        cout << "Handover Odometer: " << handoverOdometer << endl;
        cout << "Return Condition: " << returnCondition << endl;
        cout << "Return Odometer: " << returnOdometer << endl;
    }
};
class Invoice
{
private:
    int invoiceID;
    int bookingID;
    double baseCharge,lateFee,damageCharge,extraCharge;
    double totalAmount,amountPaid,balance;
    PaymentStatus paymentStatus;
public:
    Invoice()
    {
        invoiceID = 0;
        bookingID = 0;
        baseCharge = 0;
        lateFee = 0;
        damageCharge = 0;
        extraCharge = 0;
        totalAmount = 0;
        amountPaid = 0;
        balance = 0;
        paymentStatus = PaymentStatus::unpaid;
    }
    Invoice(int iID, int bID)
    {
        invoiceID = iID;
        bookingID = bID;
        baseCharge = 0;
        lateFee = 0;
        damageCharge = 0;
        extraCharge = 0;
        totalAmount = 0;
        amountPaid = 0;
        balance = 0;
        paymentStatus = PaymentStatus::unpaid;
    }
    int getInvoiceID()
    {
        return invoiceID;
    }
    int getBookingID()
    {
        return bookingID;
    }
    double getTotalAmount()
    {
        return totalAmount;
    }
    double getBalance()
    {
        return balance;
    }
    PaymentStatus getPaymentStatus()
    {
        return paymentStatus;
    }
    void calculateTotal()
    {
        totalAmount = baseCharge + lateFee + damageCharge + extraCharge;
        balance = totalAmount - amountPaid;
    }
    void addCharges(double base, double late,double damage, double extra)
    {
        if (base<0 || late<0 ||damage<0 || extra<0)
        {
            throw invalid_argument("Charges cannot be negative.");
        }
        baseCharge = base;
        lateFee = late;
        damageCharge = damage;
        extraCharge = extra;
        calculateTotal();
    }
    void recordPayment(double amount)
    {
        if (amount<=0 || amount>balance)
        {
            throw invalid_argument("Invalid payment amount.");
        }
        amountPaid += amount;
        calculateTotal();
        if (balance == 0)
        {
            paymentStatus = PaymentStatus::paid;
        }
        else
        {
            paymentStatus = PaymentStatus::partiallyPaid;
        }
    }
    double getBaseCharge()
    {
    return baseCharge;
    }

    double getLateFee()
    {
    return lateFee;
    }

    double getDamageCharge()
    {
    return damageCharge;
    }

    double getExtraCharge()
    {
    return extraCharge;
    }

    double getAmountPaid()
    {
    return amountPaid;
    }
    void displayInvoice()
    {
        cout << "Invoice ID: " << invoiceID << endl;
        cout << "Booking ID: " << bookingID << endl;
        cout << "Base Charge: " << baseCharge << endl;
        cout << "Late Fee: " << lateFee << endl;
        cout << "Damage Charge: " << damageCharge << endl;
        cout << "Extra Charge: " << extraCharge << endl;
        cout << "Total Amount: " << totalAmount << endl;
        cout << "Amount Paid: " << amountPaid << endl;
        cout << "Balance: " << balance << endl;
    }
};
class Maintenance
{
private:
    int maintenanceID,vehicleID;
    string maintenanceDate;
    double odometerLimit;
    string description;
    double maintenanceCost;
    MaintenanceStatus status;
public:
    Maintenance()
    {
        maintenanceID = 0;
        vehicleID = 0;
        maintenanceDate = "";
        odometerLimit = 0;
        description = "";
        maintenanceCost = 0;
        status = MaintenanceStatus::scheduled;
    }
    Maintenance(int mID, int vID, string date,double limit, string details)
    {
        maintenanceID = mID;
        vehicleID = vID;
        maintenanceDate = date;
        odometerLimit = limit;
        description = details;
        maintenanceCost = 0;
        status = MaintenanceStatus::scheduled;
    }
    int getMaintenanceID()
    {
        return maintenanceID;
    }
    int getVehicleID()
    {
        return vehicleID;
    }
    MaintenanceStatus getStatus()
    {
        return status;
    }
    void startMaintenance()
    {
        if (status != MaintenanceStatus::scheduled)
        {
            throw invalid_argument("Maintenance cannot be started.");
        }
        status = MaintenanceStatus::inProgress;
    }
    void completeMaintenance(double cost)
    {
        if (status != MaintenanceStatus::inProgress)
        {
            throw invalid_argument("Maintenance is not in progress.");
        }
        if (cost<0)
        {
            throw invalid_argument("Invalid maintenance cost.");
        }
        maintenanceCost = cost;
        status = MaintenanceStatus::completed;
    }
    string getMaintenanceDate()
    {
    return maintenanceDate;
    }

    double getOdometerLimit()
    {
    return odometerLimit;
    }

    string getDescription()
    {
    return description;
    }

    double getMaintenanceCost()
    {
    return maintenanceCost;
    }
    void displayMaintenance()
    {
        cout << "Maintenance ID: " << maintenanceID << endl;
        cout << "Vehicle ID: " << vehicleID << endl;
        cout << "Date: " << maintenanceDate << endl;
        cout << "Description: " << description << endl;
        cout << "Maintenance Cost: " << maintenanceCost << endl;
    }
};
bool isLeapYear(int year)
{
    if (year % 400 == 0)
    {
        return true;
    }
    if (year % 100 == 0)
    {
        return false;
    }
    if (year % 4 == 0)
    {
        return true;
    }
    return false;
}
bool isValidDate(int day, int month, int year)
{
    if (year < 2000 || month < 1 || month > 12)
    {
        return false;
    }
    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (isLeapYear(year))
    {
        daysInMonth[1] = 29;
    }
    if (day < 1 || day > daysInMonth[month - 1])
    {
        return false;
    }
    return true;
}
bool isValidTime(int hour, int minute)
{
    if (hour < 0 || hour > 23)
    {
        return false;
    }
    if (minute < 0 || minute > 59)
    {
        return false;
    }
    return true;
}
long long convertToMinutes(int day, int month, int year, int hour, int minute)
{
    long long totalDays = 0;
    for (int i = 2000; i < year; i++)
    {
        if (isLeapYear(i))
        {
            totalDays += 366;
        }
        else
        {
            totalDays += 365;
        }
    }
    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (isLeapYear(year))
    {
        daysInMonth[1] = 29;
    }
    for (int i = 0; i < month - 1; i++)
    {
        totalDays += daysInMonth[i];
    }
    totalDays += day - 1;
    return totalDays * 24 * 60 + hour * 60 + minute;
}
double calculateRentalHours(int pickupDay, int pickupMonth, int pickupYear,int pickupHour, int pickupMinute,int returnDay, 
    int returnMonth, int returnYear,int returnHour, int returnMinute)
{
    if (!isValidDate(pickupDay, pickupMonth, pickupYear) ||!isValidDate(returnDay, returnMonth, returnYear) ||!isValidTime(pickupHour, pickupMinute) ||
        !isValidTime(returnHour, returnMinute))
    {
        throw invalid_argument("Invalid date or time.");
    }
    long long pickupTime = convertToMinutes(pickupDay, pickupMonth, pickupYear,pickupHour, pickupMinute);
    long long returnTime = convertToMinutes(returnDay, returnMonth, returnYear,returnHour, returnMinute);
    if (returnTime <= pickupTime)
    {
        throw invalid_argument("Return time must be after pickup time.");
    }
    return (returnTime - pickupTime) / 60.0;
}
long long convertDateTimeToMinutes(string dateTime)
{
    if (dateTime.length() != 16 || dateTime[2] != '-' || dateTime[5] != '-' || dateTime[10] != ' ' || dateTime[13] != ':')
    {
        throw invalid_argument("Invalid date-time format.");
    }
    int day = stoi(dateTime.substr(0, 2));
    int month = stoi(dateTime.substr(3, 2));
    int year = stoi(dateTime.substr(6, 4));
    int hour = stoi(dateTime.substr(11, 2));
    int minute = stoi(dateTime.substr(14, 2));
    if (!isValidDate(day, month, year) || !isValidTime(hour, minute))
    {
        throw invalid_argument("Invalid date or time.");
    }
    return convertToMinutes(day, month, year, hour, minute);
}
double calculateRentalHours(string pickupDateTime, string returnDateTime)
{
    long long pickupTime = convertDateTimeToMinutes(pickupDateTime);
    long long returnTime = convertDateTimeToMinutes(returnDateTime);
    if (returnTime <= pickupTime)
    {
        throw invalid_argument("Return time should be after pickup time.");
    }
    return (returnTime - pickupTime) / 60.0;
}
void validateID(int id)
{
    if (id <= 0)
    {
        throw invalid_argument("ID must be positive.");
    }
}
void validateText(string value)
{
    if (value.empty())
    {
        throw invalid_argument("This field cannot be empty.");
    }
}
void validateAmount(double amount)
{
    if (amount < 0)
    {
        throw invalid_argument("Amount cannot be negative.");
    }
}
void validateSeatingCapacity(int seats)
{
    if (seats <= 0 || seats > Max_Seating_Capacity)
    {
        throw invalid_argument("Invalid seating capacity.");
    }
}
void validateCustomer(Customer& customer)
{
    validateID(customer.getCustomerID());
    validateText(customer.getName());
    validateText(customer.getContactNumber());
    validateText(customer.getLicenseNumber());
    validateText(customer.getLicenseExpiryDate());
}
void validateVehicle(Vehicle& vehicle)
{
    validateID(vehicle.getVehicleID());
    validateText(vehicle.getRegistrationNumber());
    validateText(vehicle.getCategory());
    validateSeatingCapacity(vehicle.getSeatingCapacity());
    validateAmount(vehicle.getRentalRate());
    validateAmount(vehicle.getOdometer());
    if (vehicle.getRentalRate() == 0)
    {
        throw invalid_argument("Rental rate must be greater than zero.");
    }
}
void validateBooking(Booking& booking)
{
    validateID(booking.getBookingID());
    validateID(booking.getCustomerID());
    validateID(booking.getVehicleID());
    validateText(booking.getPickupDateTime());
    validateText(booking.getReturnDateTime());
    validateText(booking.getPickupLocation());
    validateAmount(booking.getEstimatedDistance());
    if (booking.getEstimatedDistance() == 0)
    {
        throw invalid_argument("Estimated distance must be greater than zero.");
    }
    calculateRentalHours(
        booking.getPickupDateTime(),
        booking.getReturnDateTime()
    );
}
void writeBinaryString(ofstream& file, string value)
{
    size_t length = value.length();

    file.write(reinterpret_cast<char*>(&length), sizeof(length));
    file.write(value.c_str(), length);
}

string readBinaryString(ifstream& file)
{
    size_t length;

    file.read(reinterpret_cast<char*>(&length), sizeof(length));

    if (!file || length > 1000000)
    {
        throw runtime_error("Invalid string data in binary file.");
    }

    string value(length, ' ');

    if (length > 0)
    {
        file.read(&value[0], length);
    }

    if (!file)
    {
        throw runtime_error("Error reading binary file.");
    }

    return value;
}
class RentalManagementSystem
{
private:
    vector<Vehicle> vehicles;
    vector<Customer> customers;
    vector<Booking> bookings;
    vector<Rental> rentals;
    vector<Invoice> invoices;
    vector<Maintenance> maintenances;
public:
    RentalManagementSystem()
{
    cout << "Vehicle Rental Management System Started." << endl;

    try
    {
        loadTextFile();
    }
    catch (const exception& error)
    {
        cout << "Loading error: " << error.what() << endl;
    }
}
~RentalManagementSystem()
{
    try
    {
        saveTextFile();
        saveBinaryFile();

        cout << "Records saved successfully." << endl;
    }
    catch (const exception& error)
    {
        cout << "Saving error: " << error.what() << endl;
    }
}
    Vehicle* searchVehicle(int vehicleID)
{
    for (Vehicle& vehicle : vehicles)
    {
        if (vehicle.getVehicleID() == vehicleID)
        {
            return &vehicle;
        }
    }
    return nullptr;
}
Customer* searchCustomer(int customerID)
{
    for (Customer& customer : customers)
    {
        if (customer.getCustomerID() == customerID)
        {
            return &customer;
        }
    }
    return nullptr;
}
void addVehicle(Vehicle vehicle)
{
    validateVehicle(vehicle);
    for (Vehicle& existingVehicle : vehicles)
    {
        if (existingVehicle.getVehicleID() == vehicle.getVehicleID())
        {
            throw invalid_argument("Vehicle ID already exists.");
        }
        if (existingVehicle.getRegistrationNumber() == vehicle.getRegistrationNumber())
        {
            throw invalid_argument("Registration number already exists.");
        }
    }
    vehicles.push_back(vehicle);
    cout << "Vehicle added successfully." << endl;
}
void addCustomer(Customer customer)
{
    validateCustomer(customer);
    for (Customer& existingCustomer : customers)
    {
        if (existingCustomer.getCustomerID() == customer.getCustomerID())
        {
            throw invalid_argument("Customer ID already exists.");
        }
        if (existingCustomer.getLicenseNumber() == customer.getLicenseNumber())
        {
            throw invalid_argument("License number already exists.");
        }
    }
    customers.push_back(customer);
    cout << "Customer added successfully." << endl;
}
void updateVehicleRate(int vehicleID, double newRate)
{
    Vehicle* vehicle = searchVehicle(vehicleID);
    if (vehicle == nullptr)
    {
        throw invalid_argument("Vehicle not found.");
    }
    vehicle->setRentalRate(newRate);
    cout << "Vehicle rental rate updated successfully." << endl;
}
void removeVehicle(int vehicleID)
{
    for (auto it = vehicles.begin(); it != vehicles.end(); it++)
    {
        if (it->getVehicleID() == vehicleID)
        {
            if (it->getStatus() != VehicleStatus::available)
            {
                throw invalid_argument("Cannot remove a rented or maintenance vehicle.");
            }
            vehicles.erase(it);
            cout << "Vehicle removed successfully." << endl;
            return;
        }
    }
    throw invalid_argument("Vehicle not found.");
}
void updateCustomerContact(int customerID, string phone, string email)
{
    Customer* customer = searchCustomer(customerID);

    if (customer == nullptr)
    {
        throw invalid_argument("Customer not found.");
    }

    customer->updateContact(phone, email);

    cout << "Customer contact updated successfully." << endl;
}
void removeCustomer(int customerID)
{
    for (auto it = customers.begin(); it != customers.end(); it++)
    {
        if (it->getCustomerID() == customerID)
        {
            for (Booking& booking : bookings)
            {
                if (booking.getCustomerID() == customerID)
                {
                    throw invalid_argument("Cannot remove a customer with booking history.");
                }
            }
            customers.erase(it);
            cout << "Customer removed successfully." << endl;
            return;
        }
    }
    throw invalid_argument("Customer not found.");
}
void addBooking(Booking booking)
{
    validateBooking(booking);

    Customer* customer = searchCustomer(booking.getCustomerID());

    if (customer == nullptr)
    {
        throw invalid_argument("Customer does not exist.");
    }

    Vehicle* vehicle = searchVehicle(booking.getVehicleID());

    if (vehicle == nullptr)
    {
        throw invalid_argument("Vehicle does not exist.");
    }

    if (vehicle->getStatus() != VehicleStatus::available)
    {
        throw invalid_argument("Vehicle is not available.");
    }

    for (Booking& existingBooking : bookings)
    {
        if (existingBooking.getBookingID() == booking.getBookingID())
        {
            throw invalid_argument("Booking ID already exists.");
        }

        if (existingBooking.getVehicleID() == booking.getVehicleID() &&
            existingBooking.getStatus() != BookingStatus::cancelled &&
            existingBooking.getStatus() != BookingStatus::completed)
        {
            long long newPickup = convertDateTimeToMinutes(booking.getPickupDateTime());
            long long newReturn = convertDateTimeToMinutes(booking.getReturnDateTime());

            long long oldPickup = convertDateTimeToMinutes(existingBooking.getPickupDateTime());
            long long oldReturn = convertDateTimeToMinutes(existingBooking.getReturnDateTime());

            if (newPickup < oldReturn && oldPickup < newReturn)
            {
                throw invalid_argument("Vehicle already has a booking during this period.");
            }
        }
    }

    bookings.push_back(booking);

    cout << "Booking added successfully." << endl;
}
Booking* searchBooking(int bookingID)
{
    for (Booking& booking : bookings)
    {
        if (booking.getBookingID() == bookingID)
        {
            return &booking;
        }
    }

    return nullptr;
}
void cancelBooking(int bookingID)
{
    Booking* booking = searchBooking(bookingID);

    if (booking == nullptr)
    {
        throw invalid_argument("Booking not found.");
    }

    if (booking->getStatus() == BookingStatus::completed ||
        booking->getStatus() == BookingStatus::cancelled ||
        booking->getStatus() == BookingStatus::active)
    {
        throw invalid_argument("This booking cannot be cancelled.");
    }

    booking->setStatus(BookingStatus::cancelled);

    cout << "Booking cancelled successfully." << endl;
}
void confirmBooking(int bookingID)
{
    Booking* booking = searchBooking(bookingID);

    if (booking == nullptr)
    {
        throw invalid_argument("Booking not found.");
    }

    if (booking->getStatus() != BookingStatus::pending)
    {
        throw invalid_argument("Only pending bookings can be confirmed.");
    }

    booking->setStatus(BookingStatus::confirmed);

    cout << "Booking confirmed successfully." << endl;
}
void startRental(int bookingID)
{
    Booking* booking = searchBooking(bookingID);

    if (booking == nullptr)
    {
        throw invalid_argument("Booking not found.");
    }

    if (booking->getStatus() != BookingStatus::confirmed)
    {
        throw invalid_argument("Booking is not confirmed.");
    }

    Vehicle* vehicle = searchVehicle(booking->getVehicleID());

    if (vehicle == nullptr)
    {
        throw invalid_argument("Vehicle not found.");
    }

    if (vehicle->getStatus() != VehicleStatus::available)
    {
        throw invalid_argument("Vehicle is not available.");
    }

    booking->setStatus(BookingStatus::active);
    vehicle->setStatus(VehicleStatus::rented);

    cout << "Rental started successfully." << endl;
}
void markVehicleForMaintenance(int vehicleID)
{
    Vehicle* vehicle = searchVehicle(vehicleID);

    if (vehicle == nullptr)
    {
        throw invalid_argument("Vehicle not found.");
    }

    if (vehicle->getStatus() != VehicleStatus::available)
    {
        throw invalid_argument("Only available vehicles can be sent for maintenance.");
    }

    vehicle->setStatus(VehicleStatus::maintenance);

    cout << "Vehicle marked for maintenance." << endl;
}
bool isVehicleAvailable(int vehicleID)
{
    Vehicle* vehicle = searchVehicle(vehicleID);

    if (vehicle == nullptr)
    {
        throw invalid_argument("Vehicle not found.");
    }

    return vehicle->getStatus() == VehicleStatus::available;
}
int countAvailableVehicles()
{
    int count = 0;

    for (Vehicle& vehicle : vehicles)
    {
        if (vehicle.getStatus() == VehicleStatus::available)
        {
            count++;
        }
    }

    return count;
}
void recordHandover(int bookingID, int rentalID, string condition,
                    double fuelLevel, double odometer)
{
    Booking* booking = searchBooking(bookingID);

    if (booking == nullptr)
    {
        throw invalid_argument("Booking not found.");
    }

    if (booking->getStatus() != BookingStatus::active)
    {
        throw invalid_argument("Rental has not started.");
    }

    if (searchRental(bookingID) != nullptr)
    {
        throw invalid_argument("Handover already recorded.");
    }

    Vehicle* vehicle = searchVehicle(booking->getVehicleID());

    if (vehicle == nullptr)
    {
        throw invalid_argument("Vehicle not found.");
    }

    if (odometer < vehicle->getOdometer())
    {
        throw invalid_argument("Invalid odometer reading.");
    }

    Rental rental(rentalID, bookingID);

    rental.recordHandover(condition, fuelLevel, odometer);

    rentals.push_back(rental);

    vehicle->setOdometer(odometer);

    cout << "Vehicle handover recorded successfully." << endl;
}
Rental* searchRental(int bookingID)
{
    for (Rental& rental : rentals)
    {
        if (rental.getBookingID() == bookingID)
        {
            return &rental;
        }
    }

    return nullptr;
}
void recordVehicleReturn(int bookingID, string dateTime,string condition, double fuelLevel,double odometer)
{
    Booking* booking = searchBooking(bookingID);

    if (booking == nullptr)
    {
        throw invalid_argument("Booking not found.");
    }

    if (booking->getStatus() != BookingStatus::active)
    {
        throw invalid_argument("Booking is not active.");
    }

    Rental* rental = searchRental(bookingID);

    if (rental == nullptr)
    {
        throw invalid_argument("Handover record not found.");
    }

    if (rental->isReturnCompleted())
    {
        throw invalid_argument("Return already recorded.");
    }

    Vehicle* vehicle = searchVehicle(booking->getVehicleID());

    if (vehicle == nullptr)
    {
        throw invalid_argument("Vehicle not found.");
    }

    if (odometer < vehicle->getOdometer())
    {
        throw invalid_argument("Invalid odometer reading.");
    }

    rental->recordReturn(dateTime, condition, fuelLevel, odometer);

    vehicle->setOdometer(odometer);
    vehicle->setStatus(VehicleStatus::available);

    booking->setStatus(BookingStatus::completed);

    cout << "Vehicle returned successfully." << endl;
}
void generateInvoice(int invoiceID, int bookingID,
                     double damageCharge, double extraCharge)
{
    validateID(invoiceID);
    validateAmount(damageCharge);
    validateAmount(extraCharge);

    Booking* booking = searchBooking(bookingID);

    if (booking == nullptr)
    {
        throw invalid_argument("Booking not found.");
    }

    if (booking->getStatus() != BookingStatus::completed)
    {
        throw invalid_argument("Vehicle must be returned before billing.");
    }

    Rental* rental = searchRental(bookingID);

    if (rental == nullptr || !rental->isReturnCompleted())
    {
        throw invalid_argument("Return record not found.");
    }

    for (Invoice& existingInvoice : invoices)
    {
        if (existingInvoice.getInvoiceID() == invoiceID ||
            existingInvoice.getBookingID() == bookingID)
        {
            throw invalid_argument("Invoice already exists.");
        }
    }

    Vehicle* vehicle = searchVehicle(booking->getVehicleID());

    if (vehicle == nullptr)
    {
        throw invalid_argument("Vehicle not found.");
    }

    double hours = calculateRentalHours(
        booking->getPickupDateTime(),
        rental->getActualReturnDateTime()
    );

    double baseCharge = hours * vehicle->getRentalRate();
    double lateFee = 0;

    long long actualReturn = convertDateTimeToMinutes(
        rental->getActualReturnDateTime()
    );

    long long plannedReturn = convertDateTimeToMinutes(
        booking->getReturnDateTime()
    );

    if (actualReturn > plannedReturn)
    {
        lateFee = Default_Late_Fee;
    }

    Invoice invoice(invoiceID, bookingID);

    invoice.addCharges(baseCharge, lateFee, damageCharge, extraCharge);

    invoices.push_back(invoice);
    cout << "Invoice generated successfully." << endl;
}
Invoice* searchInvoice(int invoiceID)
{
    for (Invoice& invoice : invoices)
    {
        if (invoice.getInvoiceID() == invoiceID)
        {
            return &invoice;
        }
    }

    return nullptr;
}
void recordPayment(int invoiceID, double amount)
{
    validateID(invoiceID);

    if (amount <= 0)
    {
        throw invalid_argument("Payment must be greater than zero.");
    }

    Invoice* invoice = searchInvoice(invoiceID);

    if (invoice == nullptr)
    {
        throw invalid_argument("Invoice not found.");
    }

    if (invoice->getBalance() <= 0)
    {
        throw invalid_argument("Invoice is already fully paid.");
    }

    invoice->recordPayment(amount);

    cout << "Payment recorded successfully." << endl;
    cout << "Remaining Balance: " << invoice->getBalance() << endl;
}
void displayInvoice(int invoiceID)
{
    Invoice* invoice = searchInvoice(invoiceID);

    if (invoice == nullptr)
    {
        throw invalid_argument("Invoice not found.");
    }

    invoice->displayInvoice();
}
Maintenance* searchMaintenance(int maintenanceID)
{
    for (Maintenance& maintenance : maintenances)
    {
        if (maintenance.getMaintenanceID() == maintenanceID)
        {
            return &maintenance;
        }
    }

    return nullptr;
}
void scheduleMaintenance(int maintenanceID, int vehicleID,
                         string date, double odometerLimit,
                         string description)
{
    validateID(maintenanceID);
    validateID(vehicleID);
    validateText(date);
    validateText(description);

    if (odometerLimit < 0)
    {
        throw invalid_argument("Invalid odometer limit.");
    }

    if (searchMaintenance(maintenanceID) != nullptr)
    {
        throw invalid_argument("Maintenance ID already exists.");
    }

    Vehicle* vehicle = searchVehicle(vehicleID);

    if (vehicle == nullptr)
    {
        throw invalid_argument("Vehicle not found.");
    }

    if (vehicle->getStatus() != VehicleStatus::available)
    {
        throw invalid_argument("Vehicle is not available for maintenance scheduling.");
    }

    Maintenance maintenance(maintenanceID, vehicleID,
                            date, odometerLimit, description);

    maintenances.push_back(maintenance);
    vehicle->setStatus(VehicleStatus::maintenance);

    cout << "Maintenance scheduled successfully." << endl;
}
void startScheduledMaintenance(int maintenanceID)
{
    Maintenance* maintenance = searchMaintenance(maintenanceID);

    if (maintenance == nullptr)
    {
        throw invalid_argument("Maintenance record not found.");
    }

    maintenance->startMaintenance();

    cout << "Maintenance started successfully." << endl;
}
void completeScheduledMaintenance(int maintenanceID, double cost)
{
    if (cost < 0)
    {
        throw invalid_argument("Maintenance cost cannot be negative.");
    }

    Maintenance* maintenance = searchMaintenance(maintenanceID);

    if (maintenance == nullptr)
    {
        throw invalid_argument("Maintenance record not found.");
    }

    Vehicle* vehicle = searchVehicle(maintenance->getVehicleID());

    if (vehicle == nullptr)
    {
        throw invalid_argument("Vehicle not found.");
    }

    maintenance->completeMaintenance(cost);
    vehicle->setStatus(VehicleStatus::available);

    cout << "Maintenance completed successfully." << endl;
}
void displayVehicleAvailabilityReport()
{
    cout << endl;
    cout << "===== VEHICLE AVAILABILITY REPORT =====" << endl;

    cout << "Total Vehicles: " << vehicles.size() << endl;
    cout << "Available Vehicles: " << countAvailableVehicles() << endl;

    for (Vehicle& vehicle : vehicles)
    {
        vehicle.displayVehicle();
    }
}
void displayBookingHistory()
{
    cout << endl;
    cout << "===== BOOKING HISTORY =====" << endl;

    if (bookings.empty())
    {
        cout << "No booking records found." << endl;
        return;
    }

    for (Booking& booking : bookings)
    {
        booking.displayBooking();
    }
}
void displayRentalReport()
{
    cout << endl;
    cout << "===== RENTAL REPORT =====" << endl;

    if (rentals.empty())
    {
        cout << "No rental records found." << endl;
        return;
    }

    for (Rental& rental : rentals)
    {
        rental.displayRental();
    }
}
void displayMaintenanceReport()
{
    cout << endl;
    cout << "===== MAINTENANCE REPORT =====" << endl;

    if (maintenances.empty())
    {
        cout << "No maintenance records found." << endl;
        return;
    }

    for (Maintenance& maintenance : maintenances)
    {
        maintenance.displayMaintenance();
    }
}
void displayRevenueReport()
{
    double totalRevenue = 0;

    for (Invoice& invoice : invoices)
    {
        totalRevenue = totalRevenue + invoice.getTotalAmount();
    }

    cout << endl;
    cout << "===== REVENUE REPORT =====" << endl;
    cout << "Total Invoices: " << invoices.size() << endl;
    cout << "Total Billed Amount: " << totalRevenue << endl;
}
void saveTextFile()
{
    ofstream file("vehicle_rental.txt");

    if (!file)
    {
        throw runtime_error("Unable to open text file.");
    }

    file << vehicles.size() << endl;

    for (Vehicle& v : vehicles)
    {
        file << v.getVehicleID() << " "
             << quoted(v.getRegistrationNumber()) << " "
             << quoted(v.getCategory()) << " "
             << v.getSeatingCapacity() << " "
             << v.getRentalRate() << " "
             << v.getOdometer() << " "
             << static_cast<int>(v.getStatus()) << endl;
    }

    file << customers.size() << endl;

    for (Customer& c : customers)
    {
        file << c.getCustomerID() << " "
             << quoted(c.getName()) << " "
             << quoted(c.getContactNumber()) << " "
             << quoted(c.getEmail()) << " "
             << quoted(c.getLicenseNumber()) << " "
             << quoted(c.getLicenseExpiryDate()) << endl;
    }

    file << bookings.size() << endl;

    for (Booking& b : bookings)
    {
        file << b.getBookingID() << " "
             << b.getCustomerID() << " "
             << b.getVehicleID() << " "
             << quoted(b.getPickupDateTime()) << " "
             << quoted(b.getReturnDateTime()) << " "
             << quoted(b.getPickupLocation()) << " "
             << b.getEstimatedDistance() << " "
             << static_cast<int>(b.getStatus()) << endl;
    }

    file << rentals.size() << endl;

    for (Rental& r : rentals)
    {
        file << r.getRentalID() << " "
             << r.getBookingID() << " "
             << quoted(r.getHandoverCondition()) << " "
             << r.getHandoverFuel() << " "
             << r.getHandoverOdometer() << " "
             << quoted(r.getActualReturnDateTime()) << " "
             << quoted(r.getReturnCondition()) << " "
             << r.getReturnFuel() << " "
             << r.getReturnOdometer() << " "
             << r.isHandoverCompleted() << " "
             << r.isReturnCompleted() << endl;
    }

    file << invoices.size() << endl;

    for (Invoice& i : invoices)
    {
        file << i.getInvoiceID() << " "
             << i.getBookingID() << " "
             << i.getBaseCharge() << " "
             << i.getLateFee() << " "
             << i.getDamageCharge() << " "
             << i.getExtraCharge() << " "
             << i.getAmountPaid() << endl;
    }

    file << maintenances.size() << endl;

    for (Maintenance& m : maintenances)
    {
        file << m.getMaintenanceID() << " "
             << m.getVehicleID() << " "
             << quoted(m.getMaintenanceDate()) << " "
             << m.getOdometerLimit() << " "
             << quoted(m.getDescription()) << " "
             << m.getMaintenanceCost() << " "
             << static_cast<int>(m.getStatus()) << endl;
    }

    file.close();

    cout << "Records saved to text file successfully." << endl;
}
void loadTextFile()
{
    ifstream file("vehicle_rental.txt");

    if (!file)
    {
        cout << "No previous records found." << endl;
        return;
    }

    int count;
    int status;

    vehicles.clear();
    customers.clear();
    bookings.clear();
    rentals.clear();
    invoices.clear();
    maintenances.clear();

    file >> count;

    if (!file || count < 0 || count > 10000)
        throw runtime_error("Invalid vehicle records.");

    for (int i = 0; i < count; i++)
    {
        int id, seats;
        string regNo, category;
        double rate, odometer;

        file >> id >> quoted(regNo) >> quoted(category)
             >> seats >> rate >> odometer >> status;

        if (!file || status < 0 || status > 2)
            throw runtime_error("Invalid vehicle data.");

        Vehicle v(id, regNo, category, seats, rate, odometer);
        v.setStatus(static_cast<VehicleStatus>(status));
        vehicles.push_back(v);
    }

    file >> count;

    if (!file || count < 0 || count > 10000)
        throw runtime_error("Invalid customer records.");

    for (int i = 0; i < count; i++)
    {
        int id;
        string name, phone, email, license, expiry;

        file >> id >> quoted(name) >> quoted(phone)
             >> quoted(email) >> quoted(license) >> quoted(expiry);

        if (!file)
            throw runtime_error("Invalid customer data.");

        customers.push_back(Customer(id, name, phone, email, license, expiry));
    }

    file >> count;

    if (!file || count < 0 || count > 10000)
        throw runtime_error("Invalid booking records.");

    for (int i = 0; i < count; i++)
    {
        int bID, cID, vID;
        string pickup, returnTime, location;
        double distance;

        file >> bID >> cID >> vID
             >> quoted(pickup) >> quoted(returnTime)
             >> quoted(location) >> distance >> status;

        if (!file || status < 0 || status > 4)
            throw runtime_error("Invalid booking data.");

        Booking b(bID, cID, vID, pickup, returnTime, location, distance);
        b.setStatus(static_cast<BookingStatus>(status));
        bookings.push_back(b);
    }

    file >> count;

    if (!file || count < 0 || count > 10000)
        throw runtime_error("Invalid rental records.");

    for (int i = 0; i < count; i++)
    {
        int rID, bID;
        string handover, returnDate, returnCondition;
        double handoverFuel, handoverOdometer, returnFuel, returnOdometer;
        bool handoverDone, returnDone;

        file >> rID >> bID >> quoted(handover)
             >> handoverFuel >> handoverOdometer
             >> quoted(returnDate) >> quoted(returnCondition)
             >> returnFuel >> returnOdometer
             >> handoverDone >> returnDone;

        if (!file || (returnDone && !handoverDone))
            throw runtime_error("Invalid rental data.");

        Rental r(rID, bID);

        if (handoverDone)
        {
            r.recordHandover(handover, handoverFuel, handoverOdometer);
        }

        if (returnDone)
        {
            r.recordReturn(returnDate, returnCondition,
                           returnFuel, returnOdometer);
        }

        rentals.push_back(r);
    }

    file >> count;

    if (!file || count < 0 || count > 10000)
        throw runtime_error("Invalid invoice records.");

    for (int i = 0; i < count; i++)
    {
        int iID, bID;
        double base, late, damage, extra, paid;

        file >> iID >> bID >> base >> late >> damage >> extra >> paid;

        if (!file || paid < 0)
            throw runtime_error("Invalid invoice data.");

        Invoice invoice(iID, bID);
        invoice.addCharges(base, late, damage, extra);

        if (paid > 0)
            invoice.recordPayment(paid);

        invoices.push_back(invoice);
    }

    file >> count;

    if (!file || count < 0 || count > 10000)
        throw runtime_error("Invalid maintenance records.");

    for (int i = 0; i < count; i++)
    {
        int mID, vID;
        string date, description;
        double limit, cost;

        file >> mID >> vID >> quoted(date)
             >> limit >> quoted(description) >> cost >> status;

        if (!file || status < 0 || status > 2)
            throw runtime_error("Invalid maintenance data.");

        Maintenance m(mID, vID, date, limit, description);

        if (status >= 1)
            m.startMaintenance();

        if (status == 2)
            m.completeMaintenance(cost);

        maintenances.push_back(m);
    }

    if (!file)
        throw runtime_error("Error while reading saved records.");

    file.close();

    cout << "All records loaded successfully." << endl;
}
void saveBinaryFile()
{
    ofstream file("vehicle_rental.dat", ios::binary);

    if (!file)
    {
        throw runtime_error("Unable to open binary file for saving.");
    }

    // Save vehicles
    size_t count = vehicles.size();
    file.write(reinterpret_cast<const char*>(&count), sizeof(count));

    for (Vehicle& v : vehicles)
    {
        int id = v.getVehicleID();
        int seats = v.getSeatingCapacity();
        double rate = v.getRentalRate();
        double odo = v.getOdometer();
        int status = static_cast<int>(v.getStatus());

        file.write(reinterpret_cast<const char*>(&id), sizeof(id));
        writeBinaryString(file, v.getRegistrationNumber());
        writeBinaryString(file, v.getCategory());
        file.write(reinterpret_cast<const char*>(&seats), sizeof(seats));
        file.write(reinterpret_cast<const char*>(&rate), sizeof(rate));
        file.write(reinterpret_cast<const char*>(&odo), sizeof(odo));
        file.write(reinterpret_cast<const char*>(&status), sizeof(status));
    }

    // Save customers
    count = customers.size();
    file.write(reinterpret_cast<const char*>(&count), sizeof(count));

    for (Customer& c : customers)
    {
        int id = c.getCustomerID();

        file.write(reinterpret_cast<const char*>(&id), sizeof(id));
        writeBinaryString(file, c.getName());
        writeBinaryString(file, c.getContactNumber());
        writeBinaryString(file, c.getEmail());
        writeBinaryString(file, c.getLicenseNumber());
        writeBinaryString(file, c.getLicenseExpiryDate());
    }

    // Save bookings
    count = bookings.size();
    file.write(reinterpret_cast<const char*>(&count), sizeof(count));

    for (Booking& b : bookings)
    {
        int id = b.getBookingID();
        int customerID = b.getCustomerID();
        int vehicleID = b.getVehicleID();
        double distance = b.getEstimatedDistance();
        int status = static_cast<int>(b.getStatus());

        file.write(reinterpret_cast<const char*>(&id), sizeof(id));
        file.write(reinterpret_cast<const char*>(&customerID), sizeof(customerID));
        file.write(reinterpret_cast<const char*>(&vehicleID), sizeof(vehicleID));
        writeBinaryString(file, b.getPickupDateTime());
        writeBinaryString(file, b.getReturnDateTime());
        writeBinaryString(file, b.getPickupLocation());
        file.write(reinterpret_cast<const char*>(&distance), sizeof(distance));
        file.write(reinterpret_cast<const char*>(&status), sizeof(status));
    }

    // Save rentals
    count = rentals.size();
    file.write(reinterpret_cast<const char*>(&count), sizeof(count));

    for (Rental& r : rentals)
    {
        int rentalID = r.getRentalID();
        int bookingID = r.getBookingID();
        bool handoverDone = r.isHandoverCompleted();
        bool returnDone = r.isReturnCompleted();

        file.write(reinterpret_cast<const char*>(&rentalID), sizeof(rentalID));
        file.write(reinterpret_cast<const char*>(&bookingID), sizeof(bookingID));
        writeBinaryString(file, r.getHandoverCondition());
        double fuel = r.getHandoverFuel();
        double odo = r.getHandoverOdometer();
        file.write(reinterpret_cast<const char*>(&fuel), sizeof(fuel));
        file.write(reinterpret_cast<const char*>(&odo), sizeof(odo));
        writeBinaryString(file, r.getActualReturnDateTime());
        writeBinaryString(file, r.getReturnCondition());
        fuel = r.getReturnFuel();
        odo = r.getReturnOdometer();
        file.write(reinterpret_cast<const char*>(&fuel), sizeof(fuel));
        file.write(reinterpret_cast<const char*>(&odo), sizeof(odo));
        file.write(reinterpret_cast<const char*>(&handoverDone), sizeof(handoverDone));
        file.write(reinterpret_cast<const char*>(&returnDone), sizeof(returnDone));
    }

    // Save invoices
    count = invoices.size();
    file.write(reinterpret_cast<const char*>(&count), sizeof(count));

    for (Invoice& i : invoices)
    {
        int invoiceID = i.getInvoiceID();
        int bookingID = i.getBookingID();
        double base = i.getBaseCharge();
        double late = i.getLateFee();
        double damage = i.getDamageCharge();
        double extra = i.getExtraCharge();
        double paid = i.getAmountPaid();

        file.write(reinterpret_cast<const char*>(&invoiceID), sizeof(invoiceID));
        file.write(reinterpret_cast<const char*>(&bookingID), sizeof(bookingID));
        file.write(reinterpret_cast<const char*>(&base), sizeof(base));
        file.write(reinterpret_cast<const char*>(&late), sizeof(late));
        file.write(reinterpret_cast<const char*>(&damage), sizeof(damage));
        file.write(reinterpret_cast<const char*>(&extra), sizeof(extra));
        file.write(reinterpret_cast<const char*>(&paid), sizeof(paid));
    }

    // Save maintenance records
    count = maintenances.size();
    file.write(reinterpret_cast<const char*>(&count), sizeof(count));

    for (Maintenance& m : maintenances)
    {
        int id = m.getMaintenanceID();
        int vehicleID = m.getVehicleID();
        double limit = m.getOdometerLimit();
        double cost = m.getMaintenanceCost();
        int status = static_cast<int>(m.getStatus());

        file.write(reinterpret_cast<const char*>(&id), sizeof(id));
        file.write(reinterpret_cast<const char*>(&vehicleID), sizeof(vehicleID));
        writeBinaryString(file, m.getMaintenanceDate());
        file.write(reinterpret_cast<const char*>(&limit), sizeof(limit));
        writeBinaryString(file, m.getDescription());
        file.write(reinterpret_cast<const char*>(&cost), sizeof(cost));
        file.write(reinterpret_cast<const char*>(&status), sizeof(status));
    }

    if (!file)
    {
        throw runtime_error("Error while saving binary data.");
    }

    file.close();

    cout << "Binary data saved successfully." << endl;
}
void loadBinaryFile()
{
    ifstream file("vehicle_rental.dat", ios::binary);

    if (!file)
    {
        cout << "No previous binary records found." << endl;
        return;
    }

    // Read primitive values safely
    auto readValue = [&](auto& value)
    {
        file.read(reinterpret_cast<char*>(&value), sizeof(value));

        if (!file)
        {
            throw runtime_error("Error reading binary data.");
        }
    };

    size_t count;

    vehicles.clear();
    customers.clear();
    bookings.clear();
    rentals.clear();
    invoices.clear();
    maintenances.clear();

    // Load vehicles
    readValue(count);

    if (count > 10000)
        throw runtime_error("Invalid vehicle record count.");

    for (size_t i = 0; i < count; i++)
    {
        int id, seats, status;
        double rate, odo;

        readValue(id);
        string registration = readBinaryString(file);
        string category = readBinaryString(file);
        readValue(seats);
        readValue(rate);
        readValue(odo);
        readValue(status);

        if (status < 0 || status > 2)
            throw runtime_error("Invalid vehicle status.");

        Vehicle vehicle(id, registration, category, seats, rate, odo);
        vehicle.setStatus(static_cast<VehicleStatus>(status));
        vehicles.push_back(vehicle);
    }

    // Load customers
    readValue(count);

    if (count > 10000)
        throw runtime_error("Invalid customer record count.");

    for (size_t i = 0; i < count; i++)
    {
        int id;

        readValue(id);

        string name = readBinaryString(file);
        string phone = readBinaryString(file);
        string email = readBinaryString(file);
        string license = readBinaryString(file);
        string expiry = readBinaryString(file);

        Customer customer(id, name, phone, email, license, expiry);
        customers.push_back(customer);
    }

    // Load bookings
    readValue(count);

    if (count > 10000)
        throw runtime_error("Invalid booking record count.");

    for (size_t i = 0; i < count; i++)
    {
        int id, customerID, vehicleID, status;
        double distance;

        readValue(id);
        readValue(customerID);
        readValue(vehicleID);

        string pickup = readBinaryString(file);
        string returnTime = readBinaryString(file);
        string location = readBinaryString(file);

        readValue(distance);
        readValue(status);

        if (status < 0 || status > 4)
            throw runtime_error("Invalid booking status.");

        Booking booking(id, customerID, vehicleID,
                        pickup, returnTime, location, distance);

        booking.setStatus(static_cast<BookingStatus>(status));
        bookings.push_back(booking);
    }

    // Load rentals
    readValue(count);

    if (count > 10000)
        throw runtime_error("Invalid rental record count.");

    for (size_t i = 0; i < count; i++)
    {
        int rentalID, bookingID;
        double handoverFuel, handoverOdo;
        double returnFuel, returnOdo;
        bool handoverDone, returnDone;

        readValue(rentalID);
        readValue(bookingID);

        string handoverCondition = readBinaryString(file);
        readValue(handoverFuel);
        readValue(handoverOdo);

        string returnDate = readBinaryString(file);
        string returnCondition = readBinaryString(file);

        readValue(returnFuel);
        readValue(returnOdo);
        readValue(handoverDone);
        readValue(returnDone);

        Rental rental(rentalID, bookingID);

        if (handoverDone)
        {
            rental.recordHandover(
                handoverCondition,
                handoverFuel,
                handoverOdo
            );
        }

        if (returnDone)
        {
            rental.recordReturn(
                returnDate,
                returnCondition,
                returnFuel,
                returnOdo
            );
        }

        rentals.push_back(rental);
    }

    // Load invoices
    readValue(count);

    if (count > 10000)
        throw runtime_error("Invalid invoice record count.");

    for (size_t i = 0; i < count; i++)
    {
        int invoiceID, bookingID;
        double base, late, damage, extra, paid;

        readValue(invoiceID);
        readValue(bookingID);
        readValue(base);
        readValue(late);
        readValue(damage);
        readValue(extra);
        readValue(paid);

        Invoice invoice(invoiceID, bookingID);
        invoice.addCharges(base, late, damage, extra);

        if (paid > 0)
            invoice.recordPayment(paid);

        invoices.push_back(invoice);
    }

    // Load maintenance records
    readValue(count);

    if (count > 10000)
        throw runtime_error("Invalid maintenance record count.");

    for (size_t i = 0; i < count; i++)
    {
        int id, vehicleID, status;
        double limit, cost;

        readValue(id);
        readValue(vehicleID);

        string date = readBinaryString(file);

        readValue(limit);

        string description = readBinaryString(file);

        readValue(cost);
        readValue(status);

        if (status < 0 || status > 2)
            throw runtime_error("Invalid maintenance status.");

        Maintenance maintenance(
            id, vehicleID, date, limit, description
        );

        if (status >= 1)
            maintenance.startMaintenance();

        if (status == 2)
            maintenance.completeMaintenance(cost);

        maintenances.push_back(maintenance);
    }

    file.close();

    cout << "Binary records loaded successfully." << endl;
}
void displayMenu()
{
    cout << endl;
    cout << "===== VEHICLE RENTAL MANAGEMENT SYSTEM =====" << endl;
    cout << "1. Add Vehicle" << endl;
    cout << "2. Search Vehicle" << endl;
    cout << "3. Update Vehicle Rate" << endl;
    cout << "4. Remove Vehicle" << endl;
    cout << "5. Add Customer" << endl;
    cout << "6. Search Customer" << endl;
    cout << "7. Update Customer Details" << endl;
    cout << "8. Remove Customer" << endl;
    cout << "9. Add Booking" << endl;
    cout << "10. Search Booking" << endl;
    cout << "11. Confirm Booking" << endl;
    cout << "12. Cancel Booking" << endl;
    cout << "13. Start Rental" << endl;
    cout << "14. Record Vehicle Handover" << endl;
    cout << "15. Record Vehicle Return" << endl;
    cout << "16. Generate Invoice" << endl;
    cout << "17. Record Payment" << endl;
    cout << "18. Schedule Maintenance" << endl;
    cout << "19. Maintenance Reports" << endl;
    cout << "20. Vehicle Availability Report" << endl;
    cout << "21. Booking History" << endl;
    cout << "22. Revenue Report" << endl;
    cout << "23. Save Text File" << endl;
    cout << "24. Save Binary File" << endl;
    cout << "0. Exit" << endl;
    cout << "Enter your choice: ";
}
};
int main()
{
    RentalManagementSystem system;

    int choice;

    do
    {
        system.displayMenu();

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter a number." << endl;
            continue;
        }

        
        try
        {
         switch (choice)
        {
            case 0:
                cout << "Exiting the system." << endl;
                break;
        
            case 1:
            {
                int id, seats;
                 double rate, odometer;
                 string registration, category;

                 cout << "Enter Vehicle ID: ";
                 cin >> id;

                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                 cout << "Enter Registration Number: ";
                 getline(cin, registration);

                 cout << "Enter Category: ";
                 getline(cin, category);

                  cout << "Enter Seating Capacity: ";
                 cin >> seats;

                 cout << "Enter Rental Rate: ";
                 cin >> rate;

                 cout << "Enter Odometer Reading: ";
                cin >> odometer;

                 Vehicle vehicle(id, registration, category, seats, rate, odometer);
                system.addVehicle(vehicle);
                break;
            }

            case 2:
            {
             int id;

            cout << "Enter Vehicle ID: ";
            cin >> id;

             Vehicle* vehicle = system.searchVehicle(id);

             if (vehicle != nullptr)
             {
                 vehicle->displayVehicle();
            }
            else
            {
                 cout << "Vehicle not found." << endl;
             }
             break;
            }

            case 3:
            {
                 int id;
                double rate;

                 cout << "Enter Vehicle ID: ";
                cin >> id;

                 cout << "Enter New Rental Rate: ";
                 cin >> rate;

                 system.updateVehicleRate(id, rate);
                  break;
            }

            case 4:
            {
             int id;

             cout << "Enter Vehicle ID: ";
             cin >> id;

              system.removeVehicle(id);
             break;
            }

            case 5:
            {
                 int id;
                string name, phone, email, license, expiry;

                 cout << "Enter Customer ID: ";
                 cin >> id;

                 cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "Enter Name: ";
                 getline(cin, name);

                 cout << "Enter Contact Number: ";
                getline(cin, phone);

                cout << "Enter Email: ";
                getline(cin, email);

                 cout << "Enter License Number: ";
                 getline(cin, license);

                 cout << "Enter License Expiry Date: ";
                getline(cin, expiry);

                Customer customer(id, name, phone, email, license, expiry);
                system.addCustomer(customer);
                break;
            }

            case 6:
            {
                 int id;

                cout << "Enter Customer ID: ";
                cin >> id;

             Customer* customer = system.searchCustomer(id);

             if (customer != nullptr)
             {
                 customer->displayCustomer();
            }
          else
            {
                cout << "Customer not found." << endl;
            }
            break;
            }

        case 7:
        {
             int id;
            string phone, email;

             cout << "Enter Customer ID: ";
             cin >> id;

             cin.ignore(numeric_limits<streamsize>::max(), '\n');

             cout << "Enter New Contact Number: ";
             getline(cin, phone);

            cout << "Enter New Email: ";
             getline(cin, email);

             system.updateCustomerContact(id, phone, email);
             break;
        }

        case 8:
        {
             int id;

             cout << "Enter Customer ID: ";
            cin >> id;

            system.removeCustomer(id);
             break;
        }
        
        case 9:
{
    int bookingID, customerID, vehicleID;
    string pickupDateTime, returnDateTime, pickupLocation;
    double distance;

    cout << "Enter Booking ID: ";
    cin >> bookingID;

    cout << "Enter Customer ID: ";
    cin >> customerID;

    cout << "Enter Vehicle ID: ";
    cin >> vehicleID;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Pickup Date and Time (DD-MM-YYYY HH:MM): ";
    getline(cin, pickupDateTime);

    cout << "Enter Return Date and Time (DD-MM-YYYY HH:MM): ";
    getline(cin, returnDateTime);

    cout << "Enter Pickup Location: ";
    getline(cin, pickupLocation);

    cout << "Enter Estimated Distance: ";
    cin >> distance;

    Booking booking(bookingID, customerID, vehicleID,
                    pickupDateTime, returnDateTime,
                    pickupLocation, distance);

    system.addBooking(booking);
    break;
}

case 10:
{
    int id;

    cout << "Enter Booking ID: ";
    cin >> id;

    Booking* booking = system.searchBooking(id);

    if (booking != nullptr)
    {
        booking->displayBooking();
    }
    else
    {
        cout << "Booking not found." << endl;
    }
    break;
}

case 11:
{
    int id;

    cout << "Enter Booking ID to confirm: ";
    cin >> id;

    system.confirmBooking(id);
    break;
}

case 12:
{
    int id;

    cout << "Enter Booking ID to cancel: ";
    cin >> id;

    system.cancelBooking(id);
    break;
}

case 13:
{
    int id;

    cout << "Enter Booking ID to start rental: ";
    cin >> id;

    system.startRental(id);
    break;
}

case 14:
{
    int bookingID, rentalID;
    string condition;
    double fuel, odometer;

    cout << "Enter Booking ID: ";
    cin >> bookingID;

    cout << "Enter Rental ID: ";
    cin >> rentalID;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Vehicle Condition: ";
    getline(cin, condition);

    cout << "Enter Fuel Level (0-100): ";
    cin >> fuel;

    cout << "Enter Odometer Reading: ";
    cin >> odometer;

    system.recordHandover(bookingID, rentalID, condition, fuel, odometer);
    break;
}
case 15:
{
    int bookingID;
    string dateTime, condition;
    double fuel, odometer;

    cout << "Enter Booking ID: ";
    cin >> bookingID;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Return Date and Time (DD-MM-YYYY HH:MM): ";
    getline(cin, dateTime);

    cout << "Enter Return Condition: ";
    getline(cin, condition);

    cout << "Enter Return Fuel Level (0-100): ";
    cin >> fuel;

    cout << "Enter Return Odometer Reading: ";
    cin >> odometer;

    system.recordVehicleReturn(bookingID, dateTime, condition, fuel, odometer);
    break;
}

case 16:
{
    int invoiceID, bookingID;
    double damageCharge, extraCharge;

    cout << "Enter Invoice ID: ";
    cin >> invoiceID;

    cout << "Enter Booking ID: ";
    cin >> bookingID;

    cout << "Enter Damage Charge: ";
    cin >> damageCharge;

    cout << "Enter Extra Charge: ";
    cin >> extraCharge;

    system.generateInvoice(invoiceID, bookingID, damageCharge, extraCharge);
    break;
}

case 17:
{
    int invoiceID;
    double amount;

    cout << "Enter Invoice ID: ";
    cin >> invoiceID;

    cout << "Enter Payment Amount: ";
    cin >> amount;

    system.recordPayment(invoiceID, amount);
    break;
}

case 18:
{
    int maintenanceID, vehicleID;
    string date, description;
    double odometerLimit;

    cout << "Enter Maintenance ID: ";
    cin >> maintenanceID;

    cout << "Enter Vehicle ID: ";
    cin >> vehicleID;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Maintenance Date: ";
    getline(cin, date);

    cout << "Enter Odometer Limit: ";
    cin >> odometerLimit;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Maintenance Description: ";
    getline(cin, description);

    system.scheduleMaintenance(maintenanceID, vehicleID, date,
                               odometerLimit, description);
    break;
}

case 19:
{
    system.displayMaintenanceReport();
    break;
}

case 20:
{
    system.displayVehicleAvailabilityReport();
    break;
}

case 21:
{
    system.displayBookingHistory();
    break;
}

case 22:
{
    system.displayRevenueReport();
    break;
}

case 23:
{
    system.saveTextFile();
    break;
}

case 24:
{
    system.saveBinaryFile();
    break;
}
            default:
        cout << "Invalid choice." << endl;
    }
}
catch (const exception& error)
{
    cout << "Error: " << error.what() << endl;
}

    } while (choice != 0);

    return 0;
}