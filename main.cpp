/*
PROJECT 23 - VEHICLE RENTAL AND FLEET MANAGEMENT SYSTEM
Course: U26CS391 - Problem Solving using C++

HOW TO COMPILE AND RUN (VS CODE TERMINAL)

1. Open the folder that contains this file.
2. Open Terminal -> New Terminal.
3. Compile the program:

 g++ -std=c++17 -Wall -Wextra -pedantic code.cpp -o vehicle

4. Run it in PowerShell:

 .\vehicle.exe

 If you are using Command Prompt instead, type:

 vehicle.exe

5. To compile again after changing the code, close the running program first.
 If Windows says that vehicle.exe is already being used, run:

 taskkill /F /IM vehicle.exe

 Then compile again.

ABOUT THE FILES

- code.cpp contains the C++ program.
- The .txt files store readable copies of the records.
- The .dat files store the records in binary form.
- Keep the .txt and .dat files in the same folder as the program.
- Do not delete the .dat files if you want to keep the saved records.

The comments below describe the purpose of each major part. Read the function
that performs an operation before discussing that operation in your viva.
*/

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <list>
#include <set>
#include <map>
#include <queue>
#include <stack>
#include <algorithm>
#include <ctime>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <sstream>
#include <cctype>
#include <type_traits>
using namespace std;

const double DEFAULT_LATE_FEE = 300.0;
const double DEFAULT_DAMAGE_FEE = 500.0;
const int LOW_AVAILABILITY_LIMIT = 2;

// These functions take input safely and check dates before they are used.
// Keeping input validation here avoids repeating the same checks in every menu.
// --------------------------- DATE AND INPUT FUNCTIONS ---------------------------

// input function; cin/getline and input validation.
string getLine(const string& prompt) {
 cout << prompt;
 string value;
 getline(cin, value);
 size_t first = value.find_first_not_of(" \t\r\n");
 if (first == string::npos)
  throw invalid_argument("Required field cannot be blank.");
 size_t last = value.find_last_not_of(" \t\r\n");
 return value.substr(first, last - first + 1);
}

// input function; cin/getline and input validation.
int getInt(const string& prompt) {
 cout << prompt;
 int value;
 if (!(cin >> value)) {
 cin.clear();
 cin.ignore(numeric_limits<streamsize>::max(), '\n');
 throw invalid_argument("Enter a valid whole number.");
 }
 cin.ignore(numeric_limits<streamsize>::max(), '\n');
 return value;
}

// input function; cin/getline and input validation.
double getDouble(const string& prompt) {
 cout << prompt;
 double value;
 if (!(cin >> value)) {
 cin.clear();
 cin.ignore(numeric_limits<streamsize>::max(), '\n');
 throw invalid_argument("Enter a valid number.");
 }
 cin.ignore(numeric_limits<streamsize>::max(), '\n');
 if (!isfinite(value)) throw invalid_argument("Enter a finite number.");
 return value;
}

// input function; cin/getline and input validation.
bool getYesNo(const string& prompt) {
 string answer = getLine(prompt + " (y/n): ");
 char first = static_cast<char>(tolower(static_cast<unsigned char>(answer[0])));
 if (first != 'y' && first != 'n') throw invalid_argument("Enter y or n.");
 return first == 'y';
}

// date handling; string checks, date conversion, and validation.
bool validDate(const string& value) {
 if (value.size() != 10 || value[4] != '-' || value[7] != '-') return false;
 for (int i = 0; i < 10; ++i) {
 if (i == 4 || i == 7) continue;
 if (!isdigit(static_cast<unsigned char>(value[i]))) return false;
 }
 int year = stoi(value.substr(0, 4));
 int month = stoi(value.substr(5, 2));
 int day = stoi(value.substr(8, 2));
 tm parts{};
 parts.tm_year = year - 1900;
 parts.tm_mon = month - 1;
 parts.tm_mday = day;
 parts.tm_hour = 12;
 parts.tm_isdst = -1;
 mktime(&parts);
 return parts.tm_year == year - 1900 &&
 parts.tm_mon == month - 1 && parts.tm_mday == day;
}

// date handling; string checks, date conversion, and validation.
int dateNumber(const string& value) {
 if (!validDate(value)) throw invalid_argument("Date must be a real date in YYYY-MM-DD format.");
 tm parts{};
 parts.tm_year = stoi(value.substr(0, 4)) - 1900;
 parts.tm_mon = stoi(value.substr(5, 2)) - 1;
 parts.tm_mday = stoi(value.substr(8, 2));
 parts.tm_hour = 12;
 parts.tm_isdst = -1;
 time_t result = mktime(&parts);
 if (result == static_cast<time_t>(-1)) throw invalid_argument("Date calculation failed.");
 return static_cast<int>(result / (24 * 60 * 60));
}

// date handling; string checks, date conversion, and validation.
int daysBetween(const string& first, const string& last) {
 return dateNumber(last) - dateNumber(first);
}

// date handling; string checks, date conversion, and validation.
string datePart(const string& dateTime) {
 return dateTime.substr(0, 10);
}

// date handling; string checks, date conversion, and validation.
bool validDateTime(const string& value) {
 if (value.size() != 16 || value[10] != ' ') return false;
 if (!validDate(datePart(value))) return false;
 if (value[13] != ':' || !isdigit(static_cast<unsigned char>(value[11])) ||
 !isdigit(static_cast<unsigned char>(value[12])) ||
 !isdigit(static_cast<unsigned char>(value[14])) ||
 !isdigit(static_cast<unsigned char>(value[15]))) return false;
 int hour = stoi(value.substr(11, 2));
 int minute = stoi(value.substr(14, 2));
 return hour >= 0 && hour <= 23 && minute >= 0 && minute <= 59;
}

// Convert a validated date-time into seconds for accurate rental calculations.
time_t dateTimeNumber(const string& value) {
 if (!validDateTime(value))
  throw invalid_argument("Date-time must use YYYY-MM-DD HH:MM format.");
 tm parts{};
 parts.tm_year = stoi(value.substr(0, 4)) - 1900;
 parts.tm_mon = stoi(value.substr(5, 2)) - 1;
 parts.tm_mday = stoi(value.substr(8, 2));
 parts.tm_hour = stoi(value.substr(11, 2));
 parts.tm_min = stoi(value.substr(14, 2));
 parts.tm_isdst = -1;
 time_t result = mktime(&parts);
 if (result == static_cast<time_t>(-1))
  throw invalid_argument("Date-time calculation failed.");
 return result;
}

bool overlap(const string& startA, const string& endA,
 const string& startB, const string& endB) {
 return startA < endB && startB < endA;
}

// date handling; string checks, date conversion, and validation.
string todayDate() {
 time_t now = time(nullptr);
 tm* local = localtime(&now);
 if (!local) throw runtime_error("Could not read system date.");
 ostringstream output;
 output << setfill('0') << setw(4) << local->tm_year + 1900 << "-"
 << setw(2) << local->tm_mon + 1 << "-"
 << setw(2) << local->tm_mday;
 return output.str();
}

// string handling; how the text is converted to lowercase.
string lowerText(string value) {
 for (char& ch : value) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
 return value;
}

template <typename T>
// template function; T and how the same function supports different record types.
void copyText(T& destination, const string& source) {
 destination = source;
}

// Each structure groups the details that belong to one type of record.
// For example, one Vehicle variable stores all details of one vehicle.
// --------------------------- STRUCTURES ---------------------------

struct Vehicle {
 int id = 0;
 string registration, category;
 int seats = 0;
 double rate = 0, odometer = 0;
 string status = "AVAILABLE";
};

struct Customer {
 int id = 0;
 string name, phone, email, licence, licenceValidUntil;
};

struct Booking {
 int id = 0, vehicleId = 0, customerId = 0, passengers = 1;
 string pickupDateTime, returnDateTime, location, status = "PENDING";
 double estimatedDistance = 0;
};

struct Rental {
 int id = 0, bookingId = 0;
 double handoverOdometer = 0, handoverFuel = 0;
 string handoverCondition;
 double returnOdometer = 0, returnFuel = 0;
 string returnCondition, actualReturnDateTime;
 bool returned = false;
};

struct Invoice {
 int id = 0, bookingId = 0, rentalDays = 0;
 double baseCharge = 0, lateFee = 0, extraCharge = 0;
 double total = 0, amountPaid = 0, balance = 0;
};

struct Maintenance {
 int id = 0, vehicleId = 0;
 string date, description;
 double odometerAtService = 0;
 bool completed = false;
};

// Templates let the same function or class work with different data types.
// findById() is used by the system to search different record lists.
// --------------------------- FUNCTION TEMPLATES ---------------------------

template <typename T>
// function template + linear search; the loop and returned index.
int findById(const vector<T>& records, int id) {
 for (int i = 0; i < static_cast<int>(records.size()); ++i)
 if (records[i].id == id) return i;
 return -1;
}

template <typename T>
// function template; reusable code and total calculation.
void printTotal(const vector<T>& records, const string& label) {
 cout << label << records.size() << '\n';
}

template <typename T>
class DataBox {
 T value;
public:
 DataBox() : value() {}
 DataBox(const T& initial) : value(initial) {}
 T get() const { return value; }
};

// Class-template specialization.
template <>
class DataBox<string> {
 string value;
public:
 DataBox() : value("") {}
 DataBox(const string& initial) : value(initial) {}
 string get() const { return "Stored value: " + value; }
};

// FleetItem is the common parent class. The child classes give their own typeName().
// This is used to demonstrate inheritance and runtime polymorphism.
// --------------------------- INHERITANCE AND POLYMORPHISM ---------------------------

class FleetItem {
protected:
 string registration;
public:
 FleetItem() : registration("Not registered") {}
 FleetItem(const string& reg) : registration(reg) {}
 FleetItem(const FleetItem& other) : registration(other.registration) {}
 virtual string typeName() const = 0;
 // virtual function; child classes provide their own implementation.
 virtual void displayType() const {
 cout << typeName() << " - " << registration << '\n';
 }
 virtual ~FleetItem() {}
};

class RoadVehicle : public FleetItem {
public:
 RoadVehicle(const string& reg) : FleetItem(reg) {}
 string typeName() const override { return "Road vehicle"; }
};

class Car : public RoadVehicle {
public:
 Car(const string& reg) : RoadVehicle(reg) {}
 string typeName() const override { return "Car"; }
};

class Van : public FleetItem {
public:
 Van(const string& reg) : FleetItem(reg) {}
 string typeName() const override { return "Van"; }
};

class Bike : public FleetItem {
public:
 Bike(const string& reg) : FleetItem(reg) {}
 string typeName() const override { return "Bike"; }
};

// BillAmount represents a bill total. The + and > operators are given useful meanings.
// The friend function can display the private amount without making it public.
// --------------------------- OPERATOR OVERLOADING AND FRIEND FUNCTION ---------------------------

class BillAmount {
private:
 double amount;
public:
 BillAmount(double value = 0) : amount(value) { this->amount = value; }
 BillAmount operator+(const BillAmount& other) const {
 return BillAmount(amount + other.amount);
 }
 bool operator>(const BillAmount& other) const {
 return amount > other.amount;
 }
 double getAmount() const { return amount; }
 friend void showBillAmount(const BillAmount& bill);
};

// operator overloading / friend function; the special operation used here.
void showBillAmount(const BillAmount& bill) {
 cout << "Rs. " << fixed << setprecision(2) << bill.amount;
}

// Text files are easy for a person to read. Binary files are used to restore records.
// Strings are written as a length followed by their characters because std::string
// cannot safely be saved by writing the whole structure as raw bytes.
// --------------------------- FILE HANDLING: FIELD-WISE TEXT AND BINARY ---------------------------

// file handling output; ofstream and how each field is written.
void writeStringBinary(ofstream& file, const string& value) {
 size_t length = value.size();
 file.write(reinterpret_cast<const char*>(&length), sizeof(length));
 file.write(value.data(), static_cast<streamsize>(length));
}

// file handling input; ifstream and how saved fields are read back.
bool readStringBinary(ifstream& file, string& value) {
 size_t length = 0;
 if (!file.read(reinterpret_cast<char*>(&length), sizeof(length))) return false;
 if (length > 100000) throw runtime_error("Invalid string length in binary file.");
 value.assign(length, '\0');
 if (length > 0 && !file.read(&value[0], static_cast<streamsize>(length)))
 throw runtime_error("Incomplete string in binary file.");
 return true;
}

// file handling output; ofstream and how each field is written.
void writeIntBinary(ofstream& file, int value) {
 file.write(reinterpret_cast<const char*>(&value), sizeof(value));
}
// file handling output; ofstream and how each field is written.
void writeDoubleBinary(ofstream& file, double value) {
 file.write(reinterpret_cast<const char*>(&value), sizeof(value));
}
// file handling output; ofstream and how each field is written.
void writeBoolBinary(ofstream& file, bool value) {
 file.write(reinterpret_cast<const char*>(&value), sizeof(value));
}
// file handling input; ifstream and how saved fields are read back.
void readIntBinary(ifstream& file, int& value) {
 if (!file.read(reinterpret_cast<char*>(&value), sizeof(value)))
 throw runtime_error("Could not read integer from binary file.");
}
// file handling input; ifstream and how saved fields are read back.
void readDoubleBinary(ifstream& file, double& value) {
 if (!file.read(reinterpret_cast<char*>(&value), sizeof(value)))
 throw runtime_error("Could not read number from binary file.");
}
// file handling input; ifstream and how saved fields are read back.
void readBoolBinary(ifstream& file, bool& value) {
 if (!file.read(reinterpret_cast<char*>(&value), sizeof(value)))
 throw runtime_error("Could not read boolean from binary file.");
}

template <typename T>
void writeTextFile(const vector<T>& records, const string& fileName);

template <>
void writeTextFile<Vehicle>(const vector<Vehicle>& records, const string& fileName) {
 ofstream file(fileName);
 if (!file) throw runtime_error("Cannot write " + fileName);
 for (const auto& v : records)
 file << v.id << ' ' << quoted(v.registration) << ' ' << quoted(v.category)
 << ' ' << v.seats << ' ' << v.rate << ' ' << v.odometer << ' '
 << quoted(v.status) << '\n';
}

template <>
void writeTextFile<Customer>(const vector<Customer>& records, const string& fileName) {
 ofstream file(fileName);
 if (!file) throw runtime_error("Cannot write " + fileName);
 for (const auto& c : records)
 file << c.id << ' ' << quoted(c.name) << ' ' << quoted(c.phone) << ' '
 << quoted(c.email) << ' ' << quoted(c.licence) << ' '
 << quoted(c.licenceValidUntil) << '\n';
}

template <>
void writeTextFile<Booking>(const vector<Booking>& records, const string& fileName) {
 ofstream file(fileName);
 if (!file) throw runtime_error("Cannot write " + fileName);
 for (const auto& b : records)
 file << b.id << ' ' << b.vehicleId << ' ' << b.customerId << ' '
 << b.passengers << ' ' << quoted(b.pickupDateTime) << ' '
 << quoted(b.returnDateTime) << ' ' << quoted(b.location) << ' '
 << b.estimatedDistance << ' ' << quoted(b.status) << '\n';
}

template <>
void writeTextFile<Rental>(const vector<Rental>& records, const string& fileName) {
 ofstream file(fileName);
 if (!file) throw runtime_error("Cannot write " + fileName);
 for (const auto& r : records)
 file << r.id << ' ' << r.bookingId << ' ' << r.handoverOdometer << ' '
 << r.handoverFuel << ' ' << quoted(r.handoverCondition) << ' '
 << r.returnOdometer << ' ' << r.returnFuel << ' '
 << quoted(r.returnCondition) << ' ' << quoted(r.actualReturnDateTime)
 << ' ' << r.returned << '\n';
}

template <>
void writeTextFile<Invoice>(const vector<Invoice>& records, const string& fileName) {
 ofstream file(fileName);
 if (!file) throw runtime_error("Cannot write " + fileName);
 for (const auto& i : records)
 file << i.id << ' ' << i.bookingId << ' ' << i.rentalDays << ' '
 << i.baseCharge << ' ' << i.lateFee << ' ' << i.extraCharge << ' '
 << i.total << ' ' << i.amountPaid << ' ' << i.balance << '\n';
}

template <>
void writeTextFile<Maintenance>(const vector<Maintenance>& records, const string& fileName) {
 ofstream file(fileName);
 if (!file) throw runtime_error("Cannot write " + fileName);
 for (const auto& m : records)
 file << m.id << ' ' << m.vehicleId << ' ' << quoted(m.date) << ' '
 << m.odometerAtService << ' ' << quoted(m.description) << ' '
 << m.completed << '\n';
}

template <typename T>
void writeBinaryFile(const vector<T>& records, const string& fileName);

template <>
void writeBinaryFile<Vehicle>(const vector<Vehicle>& records, const string& fileName) {
 ofstream file(fileName, ios::binary);
 if (!file) throw runtime_error("Cannot open " + fileName + " for binary writing.");
 size_t count = records.size();
 file.write(reinterpret_cast<const char*>(&count), sizeof(count));
 for (const auto& v : records) {
 writeIntBinary(file, v.id); writeStringBinary(file, v.registration);
 writeStringBinary(file, v.category); writeIntBinary(file, v.seats);
 writeDoubleBinary(file, v.rate); writeDoubleBinary(file, v.odometer);
 writeStringBinary(file, v.status);
 }
 if (!file) throw runtime_error("Binary write failed: " + fileName);
}

template <>
void writeBinaryFile<Customer>(const vector<Customer>& records, const string& fileName) {
 ofstream file(fileName, ios::binary);
 if (!file) throw runtime_error("Cannot open " + fileName + " for binary writing.");
 size_t count = records.size();
 file.write(reinterpret_cast<const char*>(&count), sizeof(count));
 for (const auto& c : records) {
 writeIntBinary(file, c.id); writeStringBinary(file, c.name);
 writeStringBinary(file, c.phone); writeStringBinary(file, c.email);
 writeStringBinary(file, c.licence); writeStringBinary(file, c.licenceValidUntil);
 }
 if (!file) throw runtime_error("Binary write failed: " + fileName);
}

template <>
void writeBinaryFile<Booking>(const vector<Booking>& records, const string& fileName) {
 ofstream file(fileName, ios::binary);
 if (!file) throw runtime_error("Cannot open " + fileName + " for binary writing.");
 size_t count = records.size();
 file.write(reinterpret_cast<const char*>(&count), sizeof(count));
 for (const auto& b : records) {
 writeIntBinary(file, b.id); writeIntBinary(file, b.vehicleId);
 writeIntBinary(file, b.customerId); writeIntBinary(file, b.passengers);
 writeStringBinary(file, b.pickupDateTime); writeStringBinary(file, b.returnDateTime);
 writeStringBinary(file, b.location); writeDoubleBinary(file, b.estimatedDistance);
 writeStringBinary(file, b.status);
 }
 if (!file) throw runtime_error("Binary write failed: " + fileName);
}

template <>
void writeBinaryFile<Rental>(const vector<Rental>& records, const string& fileName) {
 ofstream file(fileName, ios::binary);
 if (!file) throw runtime_error("Cannot open " + fileName + " for binary writing.");
 size_t count = records.size();
 file.write(reinterpret_cast<const char*>(&count), sizeof(count));
 for (const auto& r : records) {
 writeIntBinary(file, r.id); writeIntBinary(file, r.bookingId);
 writeDoubleBinary(file, r.handoverOdometer); writeDoubleBinary(file, r.handoverFuel);
 writeStringBinary(file, r.handoverCondition); writeDoubleBinary(file, r.returnOdometer);
 writeDoubleBinary(file, r.returnFuel); writeStringBinary(file, r.returnCondition);
 writeStringBinary(file, r.actualReturnDateTime); writeBoolBinary(file, r.returned);
 }
 if (!file) throw runtime_error("Binary write failed: " + fileName);
}

template <>
void writeBinaryFile<Invoice>(const vector<Invoice>& records, const string& fileName) {
 ofstream file(fileName, ios::binary);
 if (!file) throw runtime_error("Cannot open " + fileName + " for binary writing.");
 size_t count = records.size();
 file.write(reinterpret_cast<const char*>(&count), sizeof(count));
 for (const auto& i : records) {
 writeIntBinary(file, i.id); writeIntBinary(file, i.bookingId);
 writeIntBinary(file, i.rentalDays); writeDoubleBinary(file, i.baseCharge);
 writeDoubleBinary(file, i.lateFee); writeDoubleBinary(file, i.extraCharge);
 writeDoubleBinary(file, i.total); writeDoubleBinary(file, i.amountPaid);
 writeDoubleBinary(file, i.balance);
 }
 if (!file) throw runtime_error("Binary write failed: " + fileName);
}

template <>
void writeBinaryFile<Maintenance>(const vector<Maintenance>& records, const string& fileName) {
 ofstream file(fileName, ios::binary);
 if (!file) throw runtime_error("Cannot open " + fileName + " for binary writing.");
 size_t count = records.size();
 file.write(reinterpret_cast<const char*>(&count), sizeof(count));
 for (const auto& m : records) {
 writeIntBinary(file, m.id); writeIntBinary(file, m.vehicleId);
 writeStringBinary(file, m.date); writeDoubleBinary(file, m.odometerAtService);
 writeStringBinary(file, m.description); writeBoolBinary(file, m.completed);
 }
 if (!file) throw runtime_error("Binary write failed: " + fileName);
}

template <typename T>
void readBinaryFile(vector<T>& records, const string& fileName);

template <>
void readBinaryFile<Vehicle>(vector<Vehicle>& records, const string& fileName) {
 ifstream file(fileName, ios::binary);
 if (!file) return; // First launch: missing file means an empty dataset.
 size_t count = 0;
 if (!file.read(reinterpret_cast<char*>(&count), sizeof(count))) {
 if (file.eof()) return;
 throw runtime_error("Could not read vehicle file header.");
 }
 if (count > 100000) throw runtime_error("Vehicle file contains an invalid record count.");
 for (size_t n = 0; n < count; ++n) {
 Vehicle v;
 readIntBinary(file, v.id); readStringBinary(file, v.registration);
 readStringBinary(file, v.category); readIntBinary(file, v.seats);
 readDoubleBinary(file, v.rate); readDoubleBinary(file, v.odometer);
 readStringBinary(file, v.status); records.push_back(v);
 }
}

template <>
void readBinaryFile<Customer>(vector<Customer>& records, const string& fileName) {
 ifstream file(fileName, ios::binary);
 if (!file) return;
 size_t count = 0;
 if (!file.read(reinterpret_cast<char*>(&count), sizeof(count))) {
 if (file.eof()) return;
 throw runtime_error("Could not read customer file header.");
 }
 if (count > 100000) throw runtime_error("Customer file contains an invalid record count.");
 for (size_t n = 0; n < count; ++n) {
 Customer c;
 readIntBinary(file, c.id); readStringBinary(file, c.name);
 readStringBinary(file, c.phone); readStringBinary(file, c.email);
 readStringBinary(file, c.licence); readStringBinary(file, c.licenceValidUntil);
 records.push_back(c);
 }
}

template <>
void readBinaryFile<Booking>(vector<Booking>& records, const string& fileName) {
 ifstream file(fileName, ios::binary);
 if (!file) return;
 size_t count = 0;
 if (!file.read(reinterpret_cast<char*>(&count), sizeof(count))) {
 if (file.eof()) return;
 throw runtime_error("Could not read booking file header.");
 }
 if (count > 100000) throw runtime_error("Booking file contains an invalid record count.");
 for (size_t n = 0; n < count; ++n) {
 Booking b;
 readIntBinary(file, b.id); readIntBinary(file, b.vehicleId);
 readIntBinary(file, b.customerId); readIntBinary(file, b.passengers);
 readStringBinary(file, b.pickupDateTime); readStringBinary(file, b.returnDateTime);
 readStringBinary(file, b.location); readDoubleBinary(file, b.estimatedDistance);
 readStringBinary(file, b.status); records.push_back(b);
 }
}

template <>
void readBinaryFile<Rental>(vector<Rental>& records, const string& fileName) {
 ifstream file(fileName, ios::binary);
 if (!file) return;
 size_t count = 0;
 if (!file.read(reinterpret_cast<char*>(&count), sizeof(count))) {
 if (file.eof()) return;
 throw runtime_error("Could not read rental file header.");
 }
 if (count > 100000) throw runtime_error("Rental file contains an invalid record count.");
 for (size_t n = 0; n < count; ++n) {
 Rental r;
 readIntBinary(file, r.id); readIntBinary(file, r.bookingId);
 readDoubleBinary(file, r.handoverOdometer); readDoubleBinary(file, r.handoverFuel);
 readStringBinary(file, r.handoverCondition); readDoubleBinary(file, r.returnOdometer);
 readDoubleBinary(file, r.returnFuel); readStringBinary(file, r.returnCondition);
 readStringBinary(file, r.actualReturnDateTime); readBoolBinary(file, r.returned);
 records.push_back(r);
 }
}

template <>
void readBinaryFile<Invoice>(vector<Invoice>& records, const string& fileName) {
 ifstream file(fileName, ios::binary);
 if (!file) return;
 size_t count = 0;
 if (!file.read(reinterpret_cast<char*>(&count), sizeof(count))) {
 if (file.eof()) return;
 throw runtime_error("Could not read invoice file header.");
 }
 if (count > 100000) throw runtime_error("Invoice file contains an invalid record count.");
 for (size_t n = 0; n < count; ++n) {
 Invoice i;
 readIntBinary(file, i.id); readIntBinary(file, i.bookingId);
 readIntBinary(file, i.rentalDays); readDoubleBinary(file, i.baseCharge);
 readDoubleBinary(file, i.lateFee); readDoubleBinary(file, i.extraCharge);
 readDoubleBinary(file, i.total); readDoubleBinary(file, i.amountPaid);
 readDoubleBinary(file, i.balance); records.push_back(i);
 }
}

template <>
void readBinaryFile<Maintenance>(vector<Maintenance>& records, const string& fileName) {
 ifstream file(fileName, ios::binary);
 if (!file) return;
 size_t count = 0;
 if (!file.read(reinterpret_cast<char*>(&count), sizeof(count))) {
 if (file.eof()) return;
 throw runtime_error("Could not read maintenance file header.");
 }
 if (count > 100000) throw runtime_error("Maintenance file contains an invalid record count.");
 for (size_t n = 0; n < count; ++n) {
 Maintenance m;
 readIntBinary(file, m.id); readIntBinary(file, m.vehicleId);
 readStringBinary(file, m.date); readDoubleBinary(file, m.odometerAtService);
 readStringBinary(file, m.description); readBoolBinary(file, m.completed);
 records.push_back(m);
 }
}

// --------------------------- MAIN APPLICATION CLASS ---------------------------

// RentalSystem keeps the records and contains the menu operations.
// The vectors hold the main records; the other STL containers support
// quick lookups, waiting bookings, and recent-action tracking.
class RentalSystem {
private:
 // STL vector: stores the vehicle records and can grow when new vehicles are added.
 vector<Vehicle> vehicles;
 vector<Customer> customers;
 vector<Booking> bookings;
 vector<Rental> rentals;
 vector<Invoice> invoices;
 vector<Maintenance> maintenance;

 // STL set: keeps registration numbers unique and supports duplicate checking.
 set<string> registrations; // unique registration numbers
 map<int, string> customerDirectory; // customer ID -> customer name
 // STL queue: processes waiting bookings in first-in, first-out order.
 queue<int> bookingQueue; // pending bookings in FIFO order
 // STL stack: stores recent actions in last-in, first-out order.
 stack<string> actionHistory; // latest action first
 // STL list: keeps the order of maintenance records.
 list<int> maintenanceOrder; // maintenance record IDs

 int nextVehicleId, nextCustomerId, nextBookingId;
 int nextRentalId, nextInvoiceId, nextMaintenanceId;
 double lateFeePerDay, damageFee;

 static int systemObjects;

 int vehiclePosition(int id) const { return findById(vehicles, id); }
 int customerPosition(int id) const { return findById(customers, id); }
 int bookingPosition(int id) const { return findById(bookings, id); }

 // searching existing records to prevent duplicate operations.
 bool hasInvoice(int bookingId) const {
 for (const auto& invoice : invoices)
 if (invoice.bookingId == bookingId) return true;
 return false;
 }

 // searching existing records to prevent duplicate operations.
 bool hasRental(int bookingId) const {
 for (const auto& rental : rentals)
 if (rental.bookingId == bookingId) return true;
 return false;
 }

 bool hasOverlap(int vehicleId, const string& pickup, const string& ret,
 int ignoredBookingId = -1) const {
 for (const auto& b : bookings) {
 if (b.vehicleId == vehicleId && b.id != ignoredBookingId &&
 (b.status == "PENDING" || b.status == "ACTIVE") &&
 overlap(pickup, ret, b.pickupDateTime, b.returnDateTime))
 return true;
 }
 return false;
 }

 // status update; how a vehicle's availability changes.
 void updateVehicleStatus(int vehicleId, const string& status) {
 int position = vehiclePosition(vehicleId);
 if (position < 0) throw invalid_argument("Related vehicle does not exist.");
 vehicles[position].status = status;
 }

 // Recursion: count bookings belonging to a customer.
 // recursion; the stopping condition and the repeated function call.
 int countCustomerBookingsRecursive(int customerId, int position) const {
 if (position >= static_cast<int>(bookings.size())) return 0;
 int current = bookings[position].customerId == customerId ? 1 : 0;
 return current + countCustomerBookingsRecursive(customerId, position + 1);
 }

 // STL containers; how set/map/queue are rebuilt from saved records.
 void rebuildIndexesAndQueue() {
 registrations.clear();
 customerDirectory.clear();
 queue<int> emptyQueue;
 bookingQueue.swap(emptyQueue);
 maintenanceOrder.clear();

 for (const auto& v : vehicles) registrations.insert(v.registration);
 for (const auto& c : customers) customerDirectory[c.id] = c.name;
 for (const auto& b : bookings)
 if (b.status == "PENDING") bookingQueue.push(b.id);
 for (const auto& m : maintenance)
 if (!m.completed) maintenanceOrder.push_back(m.id);

 for (const auto& v : vehicles) nextVehicleId = max(nextVehicleId, v.id + 1);
 for (const auto& c : customers) nextCustomerId = max(nextCustomerId, c.id + 1);
 for (const auto& b : bookings) nextBookingId = max(nextBookingId, b.id + 1);
 for (const auto& r : rentals) nextRentalId = max(nextRentalId, r.id + 1);
 for (const auto& i : invoices) nextInvoiceId = max(nextInvoiceId, i.id + 1);
 for (const auto& m : maintenance) nextMaintenanceId = max(nextMaintenanceId, m.id + 1);
 }

 // file handling + exception handling; saving/loading and error handling.
 void saveAll() const {
 try {
 writeTextFile(vehicles, "vehicles.txt");
 writeTextFile(customers, "customers.txt");
 writeTextFile(bookings, "bookings.txt");
 writeTextFile(rentals, "rentals.txt");
 writeTextFile(invoices, "invoices.txt");
 writeTextFile(maintenance, "maintenance.txt");

 writeBinaryFile(vehicles, "vehicles.dat");
 writeBinaryFile(customers, "customers.dat");
 writeBinaryFile(bookings, "bookings.dat");
 writeBinaryFile(rentals, "rentals.dat");
 writeBinaryFile(invoices, "invoices.dat");
 writeBinaryFile(maintenance, "maintenance.dat");
 } catch (const exception&) {
 cerr << "Saving failed. The error is being passed to the caller.\n";
 throw; // Meaningful exception rethrow.
 }
 }

 // file handling + exception handling; saving/loading and error handling.
 void loadAll() {
 readBinaryFile(vehicles, "vehicles.dat");
 readBinaryFile(customers, "customers.dat");
 readBinaryFile(bookings, "bookings.dat");
 readBinaryFile(rentals, "rentals.dat");
 readBinaryFile(invoices, "invoices.dat");
 readBinaryFile(maintenance, "maintenance.dat");
 rebuildIndexesAndQueue();
 }

 // display function; how the stored record fields are printed.
 void showVehicle(const Vehicle& v) const {
 cout << left << setw(5) << v.id << setw(16) << v.registration
 << setw(12) << v.category << setw(8) << v.seats
 << setw(12) << fixed << setprecision(2) << v.rate
 << setw(12) << v.odometer << v.status << '\n';
 if (lowerText(v.category) == "car") {
 Car item(v.registration);
 FleetItem* basePointer = &item;
 basePointer->displayType();
 } else if (lowerText(v.category) == "van") {
 Van item(v.registration);
 FleetItem* basePointer = &item;
 basePointer->displayType();
 } else {
 Bike item(v.registration);
 FleetItem* basePointer = &item;
 basePointer->displayType();
 }
 }

 // display function; how the stored record fields are printed.
 void showInvoice(const Invoice& i) const {
 cout << "\nInvoice ID: " << i.id << "\nBooking ID: " << i.bookingId
 << "\nRental days: " << i.rentalDays
 << "\nBase charge: Rs. " << i.baseCharge
 << "\nLate fee: Rs. " << i.lateFee
 << "\nExtra/damage charge: Rs. " << i.extraCharge
 << "\nTotal: ";
 showBillAmount(BillAmount(i.total));
 cout << "\nPaid: Rs. " << i.amountPaid
 << "\nBalance: Rs. " << i.balance << '\n';
 }

public:
 // Default constructor with initializer list.
 RentalSystem() : nextVehicleId(1), nextCustomerId(1), nextBookingId(1),
 nextRentalId(1), nextInvoiceId(1), nextMaintenanceId(1),
 lateFeePerDay(DEFAULT_LATE_FEE), damageFee(DEFAULT_DAMAGE_FEE) {
 ++systemObjects;
 loadAll();
 }

 // Parameterized constructor.
 RentalSystem(double lateRate, double damageRate)
 : nextVehicleId(1), nextCustomerId(1), nextBookingId(1),
 nextRentalId(1), nextInvoiceId(1), nextMaintenanceId(1),
 lateFeePerDay(lateRate), damageFee(damageRate) {
 if (lateRate < 0 || damageRate < 0) throw invalid_argument("Rates cannot be negative.");
 ++systemObjects;
 loadAll();
 }

 // Copy constructor.
 RentalSystem(const RentalSystem& other)
 : vehicles(other.vehicles), customers(other.customers), bookings(other.bookings),
 rentals(other.rentals), invoices(other.invoices), maintenance(other.maintenance),
 registrations(other.registrations), customerDirectory(other.customerDirectory),
 bookingQueue(other.bookingQueue), actionHistory(other.actionHistory),
 maintenanceOrder(other.maintenanceOrder), nextVehicleId(other.nextVehicleId),
 nextCustomerId(other.nextCustomerId), nextBookingId(other.nextBookingId),
 nextRentalId(other.nextRentalId), nextInvoiceId(other.nextInvoiceId),
 nextMaintenanceId(other.nextMaintenanceId), lateFeePerDay(other.lateFeePerDay),
 damageFee(other.damageFee) { ++systemObjects; }

 // constructor; object initialization and the member initializer list.
 ~RentalSystem() {
 try { saveAll(); }
 catch (const exception& error) {
 cerr << "Final save warning: " << error.what() << '\n';
 }
 --systemObjects;
 }

 static int getObjectCount() { return systemObjects; }
 // inline function + reference parameter + default argument.
 inline void setLateFee(double& rate, double newRate = DEFAULT_LATE_FEE) {
 if (newRate < 0) throw invalid_argument("Late fee cannot be negative.");
 rate = newRate;
 }
 void systemName() const { cout << "Vehicle Rental & Fleet Management System\n"; }
 // const member function; it displays information without changing the object.
 void systemName(const string& subtitle) const {
 cout << "Vehicle Rental & Fleet Management System - " << subtitle << '\n';
 }

 // Update the standard late-return and damage rates used by the system.
 void configureRates() {
 double lateRate = getDouble("Late fee per day (Rs.): ");
 double damageRate = getDouble("Default damage fee (Rs.): ");
 if (lateRate < 0 || damageRate < 0)
 throw invalid_argument("Rates cannot be negative.");
 lateFeePerDay = lateRate;
 damageFee = damageRate;
 cout << "Rates updated. Late fee: Rs. " << lateFeePerDay
 << " | Default damage fee: Rs. " << damageFee << '\n';
 }

 // --------------------------- VEHICLE MANAGEMENT ---------------------------

 // record creation; input, validation, duplicate checking, and adding to the vector.
 void addVehicle() {
 Vehicle v;
 v.id = nextVehicleId;
 v.registration = getLine("Registration number: ");
 transform(v.registration.begin(), v.registration.end(), v.registration.begin(),
 [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
 if (registrations.count(v.registration))
 throw invalid_argument("Duplicate registration number.");
 v.category = getLine("Category (Car/Van/Bike): ");
 v.seats = getInt("Seating capacity: ");
 v.rate = getDouble("Rental rate per day (Rs.): ");
 v.odometer = getDouble("Current odometer (km): ");
 if (v.seats <= 0 || v.rate <= 0 || v.odometer < 0)
 throw invalid_argument("Seats and rate must be positive; odometer cannot be negative.");
 string category = lowerText(v.category);
 if (category != "car" && category != "van" && category != "bike")
 throw invalid_argument("Category must be Car, Van or Bike.");
 v.status = "AVAILABLE";
 vehicles.push_back(v);
 ++nextVehicleId;
 registrations.insert(v.registration);
 actionHistory.push("Added vehicle " + to_string(v.id));
 saveAll();
 cout << "Vehicle registered successfully. Vehicle ID: " << v.id << '\n';
 }

 // display function; how the stored record fields are printed.
 void displayVehicles() const {
 if (vehicles.empty()) { cout << "No vehicles found.\n"; return; }
 cout << left << setw(5) << "ID" << setw(16) << "Registration"
 << setw(12) << "Category" << setw(8) << "Seats"
 << setw(12) << "Rate/day" << setw(12) << "Odometer" << "Status\n";
 for (const auto& v : vehicles) showVehicle(v);
 printTotal(vehicles, "Total vehicles: ");
 }

 // searching; how the ID is checked and not-found cases are handled.
 void searchVehicle() const {
 int id = getInt("Vehicle ID: ");
 int position = vehiclePosition(id);
 if (position == -1) { cout << "Vehicle not found.\n"; return; }
 showVehicle(vehicles[position]);
 }

 // record maintenance; finding the record before changing/removing it.
 void updateVehicle() {
 int id = getInt("Vehicle ID to update: ");
 int position = vehiclePosition(id);
 if (position == -1) throw invalid_argument("Vehicle not found.");
 Vehicle& v = vehicles[position];
 cout << "1.Category 2.Seats 3.Daily rate 4.Odometer\n";
 int choice = getInt("Update choice: ");
 if (choice == 1) {
 string category = getLine("New category (Car/Van/Bike): ");
 string lower = lowerText(category);
 if (lower != "car" && lower != "van" && lower != "bike")
 throw invalid_argument("Invalid category.");
 v.category = category;
 } else if (choice == 2) {
 int seats = getInt("New seats: ");
 if (seats <= 0) throw invalid_argument("Seats must be positive.");
 v.seats = seats;
 } else if (choice == 3) {
 double rate = getDouble("New rate: ");
 if (rate <= 0) throw invalid_argument("Rate must be positive.");
 v.rate = rate;
 } else if (choice == 4) {
 double reading = getDouble("New odometer: ");
 if (reading < v.odometer) throw invalid_argument("Odometer cannot move backwards.");
 v.odometer = reading;
 } else throw invalid_argument("Invalid update choice.");
 saveAll();
 cout << "Vehicle updated successfully.\n";
 }

 // record maintenance; finding the record before changing/removing it.
 void removeVehicle() {
 int id = getInt("Vehicle ID to remove: ");
 int position = vehiclePosition(id);
 if (position == -1) throw invalid_argument("Vehicle not found.");
 for (const auto& b : bookings)
 if (b.vehicleId == id && (b.status == "PENDING" || b.status == "ACTIVE"))
 throw invalid_argument("Vehicle has a pending/active booking.");
 registrations.erase(vehicles[position].registration);
 vehicles.erase(vehicles.begin() + position);
 saveAll();
 cout << "Vehicle removed successfully.\n";
 }

 // --------------------------- CUSTOMER MANAGEMENT ---------------------------

 // record creation; input, validation, duplicate checking, and adding to the vector.
 void addCustomer() {
 Customer c;
 c.id = nextCustomerId;
 c.name = getLine("Customer name: ");
 c.phone = getLine("Contact number: ");
 c.email = getLine("Email: ");
 c.licence = getLine("Driving licence reference: ");
 c.licenceValidUntil = getLine("Licence valid until (YYYY-MM-DD): ");
 if (!validDate(c.licenceValidUntil)) throw invalid_argument("Invalid licence date.");
 customers.push_back(c);
 ++nextCustomerId;
 customerDirectory[c.id] = c.name;
 actionHistory.push("Registered customer " + to_string(c.id));
 saveAll();
 cout << "Customer registered. Customer ID: " << c.id << '\n';
 }

 // display function; how the stored record fields are printed.
 void displayCustomers() const {
 if (customers.empty()) { cout << "No customers found.\n"; return; }
 for (const auto& c : customers)
 cout << "\nCustomer ID: " << c.id << "\nName: " << c.name
 << "\nPhone: " << c.phone << "\nEmail: " << c.email
 << "\nLicence: " << c.licence
 << "\nLicence valid until: " << c.licenceValidUntil << '\n';
 }

 // searching; how the ID is checked and not-found cases are handled.
 void searchCustomer() const {
 int id = getInt("Customer ID: ");
 int position = customerPosition(id);
 if (position == -1) { cout << "Customer not found.\n"; return; }
 const Customer& c = customers[position];
 cout << "Customer ID: " << c.id << "\nName: " << c.name
 << "\nPhone: " << c.phone << "\nEmail: " << c.email
 << "\nLicence: " << c.licence
 << "\nLicence valid until: " << c.licenceValidUntil << '\n';
 cout << "Booking history count: "
 << countCustomerBookingsRecursive(id, 0) << '\n';
 bool found = false;
 for (const auto& b : bookings) if (b.customerId == id) {
 cout << "Booking " << b.id << " | Vehicle " << b.vehicleId
 << " | " << b.status << " | " << b.pickupDateTime << '\n';
 found = true;
 }
 if (!found) cout << "No booking history for this customer.\n";
 }

 // --------------------------- RESERVATION AND AVAILABILITY ---------------------------

 // reservation workflow; validation, booking status, and queue processing.
 void createBooking() {
 Booking b;
 b.id = nextBookingId;
 b.vehicleId = getInt("Vehicle ID: ");
 b.customerId = getInt("Customer ID: ");
 int vp = vehiclePosition(b.vehicleId);
 int cp = customerPosition(b.customerId);
 if (vp == -1) throw invalid_argument("Unknown vehicle ID.");
 if (cp == -1) throw invalid_argument("Unknown customer ID.");
 if (vehicles[vp].status == "MAINTENANCE")
 throw invalid_argument("Vehicle is under maintenance.");
 b.passengers = getInt("Number of passengers: ");
 if (b.passengers <= 0 || b.passengers > vehicles[vp].seats)
 throw invalid_argument("Passenger count exceeds vehicle seating capacity.");
 b.pickupDateTime = getLine("Pickup date and time (YYYY-MM-DD HH:MM): ");
 b.returnDateTime = getLine("Return date and time (YYYY-MM-DD HH:MM): ");
 if (!validDateTime(b.pickupDateTime) || !validDateTime(b.returnDateTime) ||
 b.returnDateTime <= b.pickupDateTime)
 throw invalid_argument("Enter valid pickup/return date-times; return must be later.");
 if (dateNumber(vehicles.empty() ? "2000-01-01" : datePart(b.pickupDateTime)) >
 dateNumber(customers[cp].licenceValidUntil))
 throw invalid_argument("Driving licence expires before pickup date.");
 if (hasOverlap(b.vehicleId, b.pickupDateTime, b.returnDateTime))
 throw invalid_argument("This vehicle has an overlapping reservation.");
 b.location = getLine("Pickup location: ");
 b.estimatedDistance = getDouble("Estimated distance (km): ");
 if (b.estimatedDistance < 0) throw invalid_argument("Distance cannot be negative.");
 b.status = "PENDING";
 bookings.push_back(b);
 bookingQueue.push(b.id);
 ++nextBookingId;
 actionHistory.push("Created booking " + to_string(b.id));
 saveAll();
 cout << "Reservation created. Booking ID: " << b.id << '\n';
 }

 // display function; how the stored record fields are printed.
 void displayBookings() const {
 if (bookings.empty()) { cout << "No bookings found.\n"; return; }
 for (const auto& b : bookings)
 cout << "Booking " << b.id << " | Vehicle " << b.vehicleId
 << " | Customer " << b.customerId << " | Passengers " << b.passengers
 << " | " << b.pickupDateTime << " to " << b.returnDateTime
 << " | " << b.status << '\n';
 }

 // reservation workflow; validation, booking status, and queue processing.
 void cancelBooking() {
 int id = getInt("Booking ID to cancel: ");
 int position = bookingPosition(id);
 if (position == -1) throw invalid_argument("Booking not found.");
 if (bookings[position].status != "PENDING")
 throw invalid_argument("Only pending bookings can be cancelled.");
 bookings[position].status = "CANCELLED";
 actionHistory.push("Cancelled booking " + to_string(id));
 saveAll();
 cout << "Booking cancelled; vehicle allocation is released.\n";
 }

 // reservation workflow; validation, booking status, and queue processing.
 void processNextBooking() {
 while (!bookingQueue.empty()) {
 int id = bookingQueue.front();
 bookingQueue.pop();
 int position = bookingPosition(id);
 if (position >= 0 && bookings[position].status == "PENDING") {
 bookings[position].status = "ACTIVE";
 actionHistory.push("Processed booking " + to_string(id));
 saveAll();
 cout << "Next booking processed in FIFO order. Booking " << id << " is ACTIVE.\n";
 return;
 }
 }
 cout << "No pending bookings in the queue.\n";
 }

 // --------------------------- RENTAL, RETURN AND BILLING ---------------------------

 // rental workflow; vehicle condition, odometer, dates, and status changes.
 void recordHandover() {
 int bookingId = getInt("Booking ID for handover: ");
 int bp = bookingPosition(bookingId);
 if (bp == -1) throw invalid_argument("Booking not found.");
 if (bookings[bp].status != "ACTIVE")
 throw invalid_argument("Only an ACTIVE booking can be handed over. Process the booking first.");
 if (hasRental(bookingId)) throw invalid_argument("Handover already recorded.");
 int vp = vehiclePosition(bookings[bp].vehicleId);
 if (vp == -1) throw invalid_argument("Vehicle linked to this booking no longer exists.");
 if (vehicles[vp].status != "AVAILABLE")
 throw invalid_argument("Vehicle is not available for handover.");
 Rental r;
 r.id = nextRentalId;
 r.bookingId = bookingId;
 r.handoverOdometer = getDouble("Handover odometer: ");
 r.handoverFuel = getDouble("Handover fuel percentage (0-100): ");
 if (r.handoverOdometer < vehicles[vp].odometer ||
 r.handoverFuel < 0 || r.handoverFuel > 100)
 throw invalid_argument("Invalid handover odometer/fuel reading.");
 r.handoverCondition = getLine("Handover condition: ");
 rentals.push_back(r);
 ++nextRentalId;
 vehicles[vp].status = "RENTED";
 saveAll();
 cout << "Handover recorded. Vehicle status is RENTED.\n";
 }

 // rental workflow; vehicle condition, odometer, dates, and status changes.
 void recordReturn() {
 int bookingId = getInt("Booking ID for return: ");
 int rp = -1;
 for (int i = 0; i < static_cast<int>(rentals.size()); ++i)
 if (rentals[i].bookingId == bookingId) rp = i;
 if (rp == -1) throw invalid_argument("Handover record not found.");
 if (rentals[rp].returned || hasInvoice(bookingId))
 throw invalid_argument("This rental has already been returned and billed.");
 int bp = bookingPosition(bookingId);
 if (bp == -1) throw invalid_argument("Booking record not found.");
 if (bookings[bp].status != "ACTIVE")
 throw invalid_argument("Only an ACTIVE booking can be returned.");
 int vp = vehiclePosition(bookings[bp].vehicleId);
 if (vp == -1) throw invalid_argument("Vehicle linked to this booking was not found.");

 double newOdometer = getDouble("Return odometer: ");
 double newFuel = getDouble("Return fuel percentage (0-100): ");
 if (newOdometer < rentals[rp].handoverOdometer ||
 newFuel < 0 || newFuel > 100)
 throw invalid_argument("Invalid return readings.");
 string condition = getLine("Return condition: ");
 string actualReturn = getLine("Actual return date-time (YYYY-MM-DD HH:MM): ");
 if (!validDateTime(actualReturn) || actualReturn < bookings[bp].pickupDateTime)
 throw invalid_argument("Invalid actual return date-time.");

 // Work out all calculations before changing stored status.
 // Any part of a day is charged as one full rental day.
 double actualSeconds = difftime(dateTimeNumber(actualReturn),
 dateTimeNumber(bookings[bp].pickupDateTime));
 double plannedSeconds = difftime(dateTimeNumber(bookings[bp].returnDateTime),
 dateTimeNumber(bookings[bp].pickupDateTime));
 if (actualSeconds < 0 || plannedSeconds <= 0)
 throw invalid_argument("Invalid rental duration.");
 int actualDays = max(1, static_cast<int>(ceil(actualSeconds / 86400.0)));
 double lateSeconds = difftime(dateTimeNumber(actualReturn),
 dateTimeNumber(bookings[bp].returnDateTime));
 int lateDays = lateSeconds > 0
 ? static_cast<int>(ceil(lateSeconds / 86400.0)) : 0;

 cout << "Configured default damage fee: Rs. " << damageFee << '\n';
 double extra = getDouble("Approved damage/extra charge (Rs., 0 if none): ");
 if (extra < 0) throw invalid_argument("Extra charge cannot be negative.");
 bool payNow = getYesNo("Pay full invoice now?");
 double base = actualDays * vehicles[vp].rate;
 double late = lateDays * lateFeePerDay;
 BillAmount baseAmount(base), lateAmount(late), extraAmount(extra);
 BillAmount completeAmount = baseAmount + lateAmount + extraAmount;
 double total = completeAmount.getAmount();
 if (!isfinite(total) || total < 0) throw invalid_argument("Invoice total is invalid.");

 rentals[rp].returnOdometer = newOdometer;
 rentals[rp].returnFuel = newFuel;
 rentals[rp].returnCondition = condition;
 rentals[rp].actualReturnDateTime = actualReturn;
 rentals[rp].returned = true;
 vehicles[vp].odometer = newOdometer;
 vehicles[vp].status = "AVAILABLE";
 bookings[bp].status = "COMPLETED";

 Invoice invoice;
 invoice.id = nextInvoiceId++;
 invoice.bookingId = bookingId;
 invoice.rentalDays = actualDays;
 invoice.baseCharge = base;
 invoice.lateFee = late;
 invoice.extraCharge = extra;
 invoice.total = total;
 invoice.amountPaid = payNow ? total : 0;
 invoice.balance = total - invoice.amountPaid;
 invoices.push_back(invoice);
 actionHistory.push("Returned booking " + to_string(bookingId));
 saveAll();
 showInvoice(invoice);
 }

 // billing; charges, payments, and remaining balance.
 void recordPayment() {
 int id = getInt("Invoice ID: ");
 int position = findById(invoices, id);
 if (position == -1) throw invalid_argument("Invoice not found.");
 Invoice& invoice = invoices[position];
 if (invoice.balance <= 0) throw invalid_argument("Invoice is already fully paid.");
 double amount = getDouble("Payment amount (Rs.): ");
 if (amount <= 0 || amount > invoice.balance)
 throw invalid_argument("Payment must be positive and cannot exceed outstanding balance.");
 invoice.amountPaid += amount;
 invoice.balance = invoice.total - invoice.amountPaid;
 saveAll();
 cout << "Payment recorded. Remaining balance: Rs. "
 << fixed << setprecision(2) << invoice.balance << '\n';
 }

 // display function; how the stored record fields are printed.
 void displayInvoices() const {
 if (invoices.empty()) { cout << "No invoices found.\n"; return; }
 for (const auto& invoice : invoices) showInvoice(invoice);
 }

 // --------------------------- MAINTENANCE ---------------------------

 // maintenance module; when a vehicle is blocked and made available again.
 void scheduleMaintenance() {
 int vehicleId = getInt("Vehicle ID: ");
 int vp = vehiclePosition(vehicleId);
 if (vp == -1) throw invalid_argument("Vehicle not found.");
 if (vehicles[vp].status == "RENTED")
 throw invalid_argument("Cannot schedule maintenance while vehicle is rented.");
 for (const auto& booking : bookings) {
 if (booking.vehicleId == vehicleId &&
 (booking.status == "PENDING" || booking.status == "ACTIVE"))
 throw invalid_argument("Cancel or complete existing bookings before scheduling maintenance.");
 }
 Maintenance m;
 m.id = nextMaintenanceId;
 m.vehicleId = vehicleId;
 m.date = getLine("Maintenance date (YYYY-MM-DD): ");
 if (!validDate(m.date)) throw invalid_argument("Invalid maintenance date.");
 m.odometerAtService = getDouble("Maintenance odometer threshold: ");
 if (m.odometerAtService < vehicles[vp].odometer)
 throw invalid_argument("Maintenance threshold cannot be below current odometer.");
 m.description = getLine("Maintenance description: ");
 maintenance.push_back(m);
 maintenanceOrder.push_back(m.id);
 ++nextMaintenanceId;
 vehicles[vp].status = "MAINTENANCE";
 saveAll();
 cout << "Maintenance scheduled; vehicle is unavailable for booking.\n";
 }

 // maintenance module; when a vehicle is blocked and made available again.
 void completeMaintenance() {
 int id = getInt("Maintenance record ID: ");
 for (auto& m : maintenance) {
 if (m.id == id) {
 if (m.completed) throw invalid_argument("Maintenance already completed.");
 m.completed = true;
 bool otherPending = false;
 for (const auto& other : maintenance)
 if (other.vehicleId == m.vehicleId && !other.completed) otherPending = true;
 if (!otherPending) updateVehicleStatus(m.vehicleId, "AVAILABLE");
 saveAll();
 cout << "Maintenance marked completed.\n";
 return;
 }
 }
 throw invalid_argument("Maintenance record not found.");
 }

 // display function; how the stored record fields are printed.
 void displayMaintenance() const {
 if (maintenance.empty()) { cout << "No maintenance records.\n"; return; }
 for (const auto& m : maintenance)
 cout << "Maintenance " << m.id << " | Vehicle " << m.vehicleId
 << " | Date " << m.date << " | Odometer " << m.odometerAtService
 << " | " << m.description << " | "
 << (m.completed ? "COMPLETED" : "PENDING") << '\n';
 }

 // --------------------------- FILTERS, SORTING AND REPORTS ---------------------------

 // filtering; how records are selected using the chosen condition.
 void filterBookings() const {
 cout << "1. Filter by status\n2. Filter by pickup date\n3. Filter by vehicle category\n";
 int choice = getInt("Choice: ");
 int matches = 0;
 if (choice == 1) {
 string status = getLine("Status (PENDING/ACTIVE/COMPLETED/CANCELLED): ");
  transform(status.begin(), status.end(), status.begin(), [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
 for (const auto& b : bookings) if (b.status == status) {
 cout << "Booking " << b.id << " | Vehicle " << b.vehicleId
 << " | Status " << b.status << '\n';
 ++matches;
 }
 } else if (choice == 2) {
 string date = getLine("Pickup date (YYYY-MM-DD): ");
 if (!validDate(date)) throw invalid_argument("Invalid date.");
 for (const auto& b : bookings) if (datePart(b.pickupDateTime) == date) {
 cout << "Booking " << b.id << " | Vehicle " << b.vehicleId
 << " | Status " << b.status << '\n';
 ++matches;
 }
 } else if (choice == 3) {
 string category = lowerText(getLine("Vehicle category (Car/Van/Bike): "));
 for (const auto& b : bookings) {
 int vp = vehiclePosition(b.vehicleId);
 if (vp >= 0 && lowerText(vehicles[vp].category) == category) {
 cout << "Booking " << b.id << " | Vehicle " << b.vehicleId
 << " | Category " << vehicles[vp].category
 << " | Status " << b.status << '\n';
 ++matches;
 }
 }
 } else throw invalid_argument("Invalid filter choice.");
 if (matches == 0) cout << "No records match this filter.\n";
 }

 // sorting; the comparison rule and sort() algorithm.
 void sortVehicles() const {
 if (vehicles.empty()) { cout << "No vehicles to sort.\n"; return; }
 // Dynamic memory: allocate exactly enough space for the current fleet.
 Vehicle* sorted = new Vehicle[vehicles.size()];
 for (size_t i = 0; i < vehicles.size(); ++i) sorted[i] = vehicles[i];

 cout << "1. Sort by rental rate\n2. Sort by registration\n3. Sort by odometer\n";
 int choice = getInt("Choice: ");
 if (choice == 1)
 sort(sorted, sorted + vehicles.size(), [](const Vehicle& a, const Vehicle& b) {
 return a.rate < b.rate;
 });
 else if (choice == 2)
 sort(sorted, sorted + vehicles.size(), [](const Vehicle& a, const Vehicle& b) {
 return a.registration < b.registration;
 });
 else if (choice == 3)
 sort(sorted, sorted + vehicles.size(), [](const Vehicle& a, const Vehicle& b) {
 return a.odometer < b.odometer;
 });
 else {
 delete[] sorted;
 throw invalid_argument("Invalid sort choice.");
 }

 for (Vehicle* current = sorted; current < sorted + vehicles.size(); ++current)
 showVehicle(*current);
 delete[] sorted;
 }

 // reports; how the report totals or selects matching records.
 void reports() const {
 cout << "\n1. Fleet availability\n2. Booking history\n3. Revenue and outstanding balance\n"
 << "4. Late returns\n5. Maintenance due\n6. Low availability\n"
 << "7. Filter bookings\n8. Sort vehicles\n9. Module summary\n"
 << "10. Exception report (pending/overdue/low availability)\n";
 int choice = getInt("Report choice: ");
 if (choice == 1) {
 int available = 0, rented = 0, service = 0;
 int categoryTable[3][2] = {}; // 2D array: category x available/other
 for (const auto& v : vehicles) {
 int row = lowerText(v.category) == "car" ? 0 :
 (lowerText(v.category) == "van" ? 1 : 2);
 int col = v.status == "AVAILABLE" ? 0 : 1;
 categoryTable[row][col]++;
 if (v.status == "AVAILABLE") ++available;
 else if (v.status == "RENTED") ++rented;
 else ++service;
 }
 cout << "Fleet total: " << vehicles.size() << " | Available: " << available
 << " | Rented: " << rented << " | Maintenance: " << service << '\n';
 cout << "Category table (Car/Van/Bike; available/other): ";
 for (int row = 0; row < 3; ++row)
 cout << "[" << categoryTable[row][0] << "," << categoryTable[row][1] << "] ";
 cout << '\n';
 } else if (choice == 2) {
 displayBookings();
 } else if (choice == 3) {
 double received = 0, outstanding = 0;
 for (const auto& invoice : invoices) {
 received += invoice.amountPaid;
 outstanding += invoice.balance;
 }
 DataBox<double> revenueReport(received);
 DataBox<double> balanceReport(outstanding);
 cout << "Revenue received: Rs. " << revenueReport.get()
 << " | Outstanding: Rs. " << balanceReport.get() << '\n';
 } else if (choice == 4) {
 int count = 0;
 for (const auto& r : rentals) {
 int bp = bookingPosition(r.bookingId);
 if (r.returned && bp >= 0 &&
 r.actualReturnDateTime > bookings[bp].returnDateTime) {
 cout << "Late return: booking " << r.bookingId << " on "
 << r.actualReturnDateTime << '\n';
 ++count;
 }
 }
 if (count == 0) cout << "No late returns found.\n";
 } else if (choice == 5) {
 int count = 0;
 for (const auto& m : maintenance) if (!m.completed) {
 int vp = vehiclePosition(m.vehicleId);
 bool dateDue = m.date <= todayDate();
 bool odometerDue = vp >= 0 && vehicles[vp].odometer >= m.odometerAtService;
 if (dateDue || odometerDue) {
 cout << "Due maintenance " << m.id << " | vehicle "
 << m.vehicleId << " | date " << m.date
 << (odometerDue ? " | odometer threshold reached" : "") << '\n';
 ++count;
 }
 }
 if (count == 0) cout << "No maintenance due.\n";
 } else if (choice == 6) {
 int available = 0;
 for (const auto& v : vehicles) if (v.status == "AVAILABLE") ++available;
 if (available < LOW_AVAILABILITY_LIMIT)
 cout << "Low availability warning. Available vehicles: " << available << '\n';
 else cout << "Availability is sufficient. Available vehicles: " << available << '\n';
 } else if (choice == 7) filterBookings();
 else if (choice == 8) sortVehicles();
 else if (choice == 9) {
 cout << "Vehicles: " << vehicles.size() << '\n';
 cout << "Customers: " << customers.size() << '\n';
 cout << "Bookings: " << bookings.size() << '\n';
 cout << "Rentals: " << rentals.size() << '\n';
 cout << "Invoices: " << invoices.size() << '\n';
 cout << "Maintenance records: " << maintenance.size() << '\n';
 double total = 0;
 for (const auto& i : invoices) total += i.total;
 cout << "Total billed: Rs. " << total << '\n';
 } else if (choice == 10) {
 int pendingBookings = 0, overdueBookings = 0, dueServices = 0;
 string today = todayDate();
 for (const auto& b : bookings) {
 if (b.status == "PENDING") {
 cout << "Pending booking: " << b.id << '\n';
 ++pendingBookings;
 }
 if (b.status == "ACTIVE" && dateTimeNumber(b.returnDateTime) < time(nullptr)) {
 cout << "Overdue active booking: " << b.id << '\n';
 ++overdueBookings;
 }
 }
 for (const auto& m : maintenance) if (!m.completed) {
 int vp = vehiclePosition(m.vehicleId);
 if (m.date <= today || (vp >= 0 && vehicles[vp].odometer >= m.odometerAtService)) {
 cout << "Maintenance due: " << m.id << '\n';
 ++dueServices;
 }
 }
 int available = 0;
 for (const auto& v : vehicles) if (v.status == "AVAILABLE") ++available;
 if (available < LOW_AVAILABILITY_LIMIT)
 cout << "Low fleet availability: " << available << " vehicle(s) available.\n";
 if (pendingBookings + overdueBookings + dueServices == 0 &&
 available >= LOW_AVAILABILITY_LIMIT)
 cout << "No exception records found.\n";
 } else throw invalid_argument("Invalid report choice.");
 }

 // Function pointer chooses a meaningful billing calculation.
 // static member function; the calculation and why it does not need an object.
 static double baseChargeCalculation(double rate, double days) {
 return rate * days;
 }
 // static member function; the calculation and why it does not need an object.
 static double distanceChargeCalculation(double rate, double distance) {
 return rate * distance;
 }
 // billing; charges, payments, and remaining balance.
 void billingCalculator() const {
 cout << "1. Daily rental estimate\n2. Distance estimate\n";
 int choice = getInt("Choice: ");
 double (*calculation)(double, double) = nullptr;
 if (choice == 1) calculation = baseChargeCalculation;
 else if (choice == 2) calculation = distanceChargeCalculation;
 else throw invalid_argument("Invalid calculation choice.");
 double rate = getDouble("Rate: ");
 double quantity = getDouble(choice == 1 ? "Number of days: " : "Distance: ");
 if (rate < 0 || quantity < 0) throw invalid_argument("Values cannot be negative.");
 cout << "Estimated amount: Rs. " << calculation(rate, quantity) << '\n';
 }

 // concept demonstration; identify the C++ concept being demonstrated in each example.
 void showConceptSummary() const {
 cout << "\n--- Project concept integration ---\n";
 cout << "STL containers: vector records, list maintenance order, set registrations,\n"
 << "map customer directory, queue booking order, stack action history.\n";
 vector<int> ids;
 for (const auto& v : vehicles) ids.push_back(v.id);
 if (!ids.empty()) {
 cout << "find(): " << (find(ids.begin(), ids.end(), ids.front()) != ids.end() ? "Found" : "Not found") << '\n';
 cout << "count(): " << count(ids.begin(), ids.end(), ids.front()) << '\n';
 cout << "max_element(): " << *max_element(ids.begin(), ids.end()) << '\n';
 sort(ids.begin(), ids.end());
 cout << "sort(): vehicle IDs sorted using an iterator: ";
 for (vector<int>::iterator it = ids.begin(); it != ids.end(); ++it)
 cout << *it << " ";
 cout << '\n';
 } else cout << "No vehicle IDs available for algorithm operations.\n";

 DataBox<int> integerBox(23);
 DataBox<string> stringBox("Fleet data");
 cout << "Function/class template example: " << integerBox.get()
 << " | " << stringBox.get() << '\n';

 BillAmount first(100), second(250);
 BillAmount total = first + second;
 cout << "Overloaded + result: ";
 showBillAmount(total);
 cout << '\n';

 Car car("TN-01-AA-1234");
 Van van("TN-02-BB-5678");
 FleetItem* item = &car;
 item->displayType();
 item = &van;
 item->displayType();

 int sample[3] = {1, 2, 3}; // one-dimensional array
 int* pointer = sample;
 cout << "Pointer arithmetic example: " << *pointer << ", "
 << *(pointer + 1) << ", " << *(pointer + 2) << '\n';

 double fee = lateFeePerDay;
 const_cast<RentalSystem*>(this)->setLateFee(fee);
 cout << "Configured late fee per day: Rs. " << fee << '\n';
 cout << "RentalSystem objects currently alive: " << getObjectCount() << '\n';
 }

 // STL stack; last-in, first-out action history.
 void saveAndShowHistory() const {
 saveAll();
 cout << "All records saved to text and field-wise binary files.\n";
 if (actionHistory.empty()) cout << "No actions in this session.\n";
 else cout << "Most recent action: " << actionHistory.top() << '\n';
 }
};

int RentalSystem::systemObjects = 0;

// Function prototypes for the menu functions.
void vehicleMenu(RentalSystem& system);
void customerMenu(RentalSystem& system);
void bookingMenu(RentalSystem& system);
void rentalMenu(RentalSystem& system);
void maintenanceMenu(RentalSystem& system);

// --------------------------- MENUS ---------------------------

// Catch exceptions at menu boundaries so the application continues.
// menu function; the switch/choice flow and how it calls the selected operation.
void vehicleMenu(RentalSystem& system) {
 int choice = -1;
 while (choice != 0) {
 cout << "\n--- VEHICLE MANAGEMENT ---\n1.Add 2.Display 3.Search 4.Update 5.Remove 0.Back\n";
 try {
 choice = getInt("Choice: ");
 if (choice == 1) system.addVehicle();
 else if (choice == 2) system.displayVehicles();
 else if (choice == 3) system.searchVehicle();
 else if (choice == 4) system.updateVehicle();
 else if (choice == 5) system.removeVehicle();
 else if (choice != 0) cout << "Invalid selection.\n";
 } catch (const exception& error) { cout << "Error: " << error.what() << '\n'; }
 }
}

// menu function; the switch/choice flow and how it calls the selected operation.
void customerMenu(RentalSystem& system) {
 int choice = -1;
 while (choice != 0) {
 cout << "\n--- CUSTOMER MANAGEMENT ---\n1.Register 2.Display 3.Search/history 0.Back\n";
 try {
 choice = getInt("Choice: ");
 if (choice == 1) system.addCustomer();
 else if (choice == 2) system.displayCustomers();
 else if (choice == 3) system.searchCustomer();
 else if (choice != 0) cout << "Invalid selection.\n";
 } catch (const exception& error) { cout << "Error: " << error.what() << '\n'; }
 }
}

// menu function; the switch/choice flow and how it calls the selected operation.
void bookingMenu(RentalSystem& system) {
 int choice = -1;
 while (choice != 0) {
 cout << "\n--- RESERVATIONS ---\n1.Create booking 2.Display 3.Cancel pending 4.Process next (FIFO) 0.Back\n";
 try {
 choice = getInt("Choice: ");
 if (choice == 1) system.createBooking();
 else if (choice == 2) system.displayBookings();
 else if (choice == 3) system.cancelBooking();
 else if (choice == 4) system.processNextBooking();
 else if (choice != 0) cout << "Invalid selection.\n";
 } catch (const exception& error) { cout << "Error: " << error.what() << '\n'; }
 }
}

// menu function; the switch/choice flow and how it calls the selected operation.
void rentalMenu(RentalSystem& system) {
 int choice = -1;
 while (choice != 0) {
 cout << "\n--- RENTAL / RETURN / BILLING ---\n"
 << "1.Handover 2.Return + invoice 3.Display invoices 4.Record partial payment 0.Back\n";
 try {
 choice = getInt("Choice: ");
 if (choice == 1) system.recordHandover();
 else if (choice == 2) system.recordReturn();
 else if (choice == 3) system.displayInvoices();
 else if (choice == 4) system.recordPayment();
 else if (choice != 0) cout << "Invalid selection.\n";
 } catch (const exception& error) { cout << "Error: " << error.what() << '\n'; }
 }
}

// menu function; the switch/choice flow and how it calls the selected operation.
void maintenanceMenu(RentalSystem& system) {
 int choice = -1;
 while (choice != 0) {
 cout << "\n--- MAINTENANCE ---\n1.Schedule 2.Complete 3.Display 0.Back\n";
 try {
 choice = getInt("Choice: ");
 if (choice == 1) system.scheduleMaintenance();
 else if (choice == 2) system.completeMaintenance();
 else if (choice == 3) system.displayMaintenance();
 else if (choice != 0) cout << "Invalid selection.\n";
 } catch (const exception& error) { cout << "Error: " << error.what() << '\n'; }
 }
}

// main() creates the system object and keeps showing the menu until the user exits.
// program entry point; object creation, main menu loop, and exception handling.
int main() {
 try {
 RentalSystem system;
 system.systemName("Project 23");
 int choice = -1;
 while (choice != 0) {
 cout << "================ MAIN MENU ================"<<endl;
 cout<< "1.Vehicle management\n2.Customer management\n3.Reservation management\n"
 << "4.Rental, return and billing\n5.Maintenance management\n"
 << "6.Reports and filters\n7.Billing calculator\n8.Save records / action history\n"
 << "9.C++ concept summary\n10.Configure billing rates\n0.Exit\n============================================\n";
 try {
 choice = getInt("Enter choice: ");
 if (choice == 1) vehicleMenu(system);
 else if (choice == 2) customerMenu(system);
 else if (choice == 3) bookingMenu(system);
 else if (choice == 4) rentalMenu(system);
 else if (choice == 5) maintenanceMenu(system);
 else if (choice == 6) system.reports();
 else if (choice == 7) system.billingCalculator();
 else if (choice == 8) system.saveAndShowHistory();
 else if (choice == 9) system.showConceptSummary();
 else if (choice == 10) system.configureRates();
 else if (choice != 0) cout << "Invalid menu selection. Try again.\n";
 } catch (const exception& error) {
 cout << "Error: " << error.what() << '\n';
 }
 }
 system.saveAndShowHistory();
 cout << "Thank you for using the system.\n";
 } catch (const exception& error) {
 cerr << "Application could not start: " << error.what() << '\n';
 return 1;
 }
 return 0;
}
