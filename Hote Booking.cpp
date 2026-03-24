#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <string>
using namespace std;



// Function to add extra charges for additional bed
double addition(int checkin) {
    string cancel, pay;
    double bed;

    cout << "\nNo. of extra bed (1 bed = PHP 2,000/night): ";
    cin >> bed;
    cout << endl;

    cout << "Do you want free cancellation policy? (PHP 2,000) (yes/no): ";
    cin >> cancel;
    cout << "Do you want to pay now or anytime between the current date and 3 days before the check-in date? If you pay 3 days before check-in date, you will be charged a total of PHP 300 (yes/no)" << endl;
    cin >> pay;
    double total = 0;
    bed = bed * 2000 * checkin;

    if (cancel == "yes") {
        total += 2000; // price for one night
    } else if (cancel == "no") {
        total += 0;
    }

    if (pay == "yes") {
        total += 0;
    } else if (pay == "no") {
        total += 300;
    }

    total = total + bed;
    return total;
}

// Function to check room availability and assign room number
int getAvailableRoom(int roomType, vector<bool>& isAvailable) {
    int roomNumber;
    int startRoom = (roomType == 1) ? 100 : 301;
    int endRoom = (roomType == 1) ? 300 : 500;

    // Find an available room within the specified room type range
    for (roomNumber = startRoom; roomNumber <= endRoom; roomNumber++) {
        int index = roomNumber - 100;
        if (isAvailable[index]) {
            isAvailable[index] = false; // Mark the room as occupied
            return roomNumber;
        }
    }

    // No room available
    cout << "Sorry, there are no rooms available for the selected room type." << endl;
    return 0;
}

// Function to handle payment and generate receipt
void payment(double sum, double addf, string firstName,  string lastName, string address, string email, string phnum, int roomType, int people, int day1, int month1, int year1, int day2, int month2, int year2, int days, vector<bool>& isAvailable) {
    double tax = 0;
    double total = 0;
    tax = (sum + addf) * 0.1;
    total = tax + sum + addf;

    string room_type = (roomType == 1) ? "Okielah" : "Shallah";

    int roomNumber = getAvailableRoom(roomType, isAvailable);
    if (roomNumber == 0) {
        // Handle no room available scenario (e.g., offer alternative room type or ask to try again later)
        return;
    }

    system ("PAUSE");
    system ("CLS");

    // Output receipt information to console

    cout << "\********************************\n";
    cout <<  "           ANGCRILAH           \n";
    cout <<  "         ONLINE RECEIPT         \n";
    cout <<  "\            (HOTEL)            \n";
    cout << "\"Come! so we'll have an income.\" \n";
    cout << "\********************************\n" << endl;
    cout << "Name: " << firstName << " " << lastName << endl;
    cout << "Address : " << address << endl;
    cout << "Email Address: " << email << endl;
    cout << "Phone Number : " << phnum << endl << endl;
    cout << "Room Type\t\t: " << room_type << endl;
    cout << "Room Number \t\t: " << roomNumber << endl;
    cout << "No. of People \t\t: " << people << " people" << endl;
    cout << "Check-in Date \t\t: " << day1 << "/" << month1 << "/" << year1 << endl;
    cout << "Check-out Date \t\t: " << day2 << "/" << month2 << "/" << year2 << endl;
    cout << "Duration Stayed \t: " << days << " days" << endl << endl;
    cout << "Room Price\t\t: PHP " << sum << endl;
    cout << "Additional Fees \t: PHP " << addf << endl;
    cout << "Service Tax (10%)\t: PHP " << tax << endl;
    cout << "Final Total \t\t: PHP " << total << endl << endl;

    // Output receipt information to file
    ofstream myfile("receipt.txt");
    if (myfile.is_open()) {
        myfile << "\******************************\n";
        myfile << "\           ANGCRILAH  \n";
        myfile << "         ONLINE RECEIPT     \n";
        myfile << "\            (HOTEl)  \n";
        myfile << "\"Come! so we'll have an income.\" \n";
        myfile << "\******************************* \n" << endl;
        myfile << "Name: " << firstName << " " << lastName << endl;
        myfile << "Address : " << address << endl;
        myfile << "Email Address : " << email << endl;
        myfile << "Phone Number : " << phnum << endl << endl;
        myfile << "Room Type\t\t: " << room_type << endl;
        myfile << "Room Number \t\t: " << roomNumber << endl;
        myfile << "No. of People \t\t: " << people << " people" << endl;
        myfile << "Check-in Date \t\t: " << day1 << "/" << month1 << "/" << year1 << endl;
        myfile << "Check-out Date \t\t: " << day2 << "/" << month2 << "/" << year2 << endl;
        myfile << "Duration Stayed \t: " << days << " days" << endl << endl;
        myfile << "Room Price\t\t: PHP " << sum << endl;
        myfile << "Additional Fees \t: PHP " << addf << endl;
        myfile << "Service Tax (10%)\t: PHP " << tax << endl;
        myfile << "Final Total \t\t: PHP " << total << endl << endl;
        myfile << "Thank you for booking with us! Enjoy your stay!" << endl;
        myfile << "For more information, contact us at 02-211213 or visit our instagram @angcrilahgrandeluxehotel" << endl;
        myfile.close();
    } else {
        cout << "Unable to open file 'receipt.txt'" << endl;
    }
}

// Function to calculate number of days between two dates
double date(int day1, int month1, int year1, int day2, int month2, int year2) {
    int difference;
    struct tm a = {0,0,0,day1,month1-1,year1-1900};
    struct tm b = {0,0,0,day2,month2-1,year2-1900};
    time_t x = mktime(&a);
    time_t y = mktime(&b);
    if (x != -1 && y != -1) {
        difference = difftime(y, x) / (60*60*24);
    }
    return difference;
}

int main() {
    string firstName, lastName, address, email, phnum, verificationCode, add, request;
    int room, people, day1, month1, year1, day2, month2, year2;

    vector<bool> isAvailable(401, true); // Initialize all rooms (100-500) as available

    do {

    cout << "*****************************************************************************************" << endl;
    cout << "*                                                                                       *" << endl;
    cout << "*                                  ANGCRILAH HOTEL                                      *" << endl;
    cout << "*                            WELCOME TO OUR LUXURY HOTEL                                *" << endl;
    cout << "*                          \"Come! so we'll have an income.\"                             *" << endl;
    cout << "*                                                                                       *" << endl;
    cout << "*****************************************************************************************" << endl;
    cout << "                                                  " << endl;

    system ("PAUSE");
    system ("CLS");
cout << "---------------------------------------------------------------------------------------------------\n";
cout << "We are glad you are here! Please provide the following information to proceed with your booking:\n";
cout << "---------------------------------------------------------------------------------------------------\n";

 string name;
 string verificationCode;

        cout << "                                                  " << endl;
        cout << "Customer Information" << endl;
        cout << "                                                  " << endl;
        cout << "Enter your Name: ";
        cin >> firstName >> lastName;
        cout << "Enter your Address: ";
        cin >> address;
        cout << "Enter your Email Address: ";
        cin >> email;
        cout << "Enter your Phone number: ";
        cin >> phnum;
        cout << "                                                  " << endl;
        cout << "\nTo secure your booking, a verification has been sent to your email address." << endl;


        do {
        cout << "Please enter the 6 digits verification code: ";
        cin >> verificationCode;
        cout << "                                                  " << endl;

        if (verificationCode.length() == 6) {
            cout << "Verification successful! Your booking is now confirmed." << endl;
            cout << "                                                  " << endl;
        } else {
            cout << "Verification failed. Please enter a 6-digit code." << endl;
            cout << "                                                  " << endl;
        }
    } while (verificationCode.length() != 6);

    system ("PAUSE");
    system ("CLS");

        cout << "                                                  " << endl;
        cout << "Booking Details "<< endl;
        cout << "\nEnter the check-in date (day, month, year): "<< endl;
        cin >> day1 >> month1 >> year1;
        cout << "Enter the number of People: "<< endl;
        cin >> people;
        cout << "Choose your preferred room" << endl;
        cout << "Press '1' for Okielah Luxury Rooms(100-300)" << endl;
        cout << "Press '2' for Shallah Grand Rooms (301-500)" << endl;
        cout << "Room choice:" << endl;
        cin >> room;
        cout << "Enter your check-out date (day, month, year): " << endl;
        cin >> day2 >> month2 >> year2;

        double days = date(day1, month1, year1, day2, month2, year2); // Calculate number of days

        // Calculate room price based on chosen room type, number of people, and days
        double sum = 0;
        if (people <= 2 && people > 0) {
            sum = (room == 1) ? 1500 * days : 2000 * days;
        } else if (people <= 4 && people > 2) {
            sum = (room == 1) ? 2000 * days : 2500 * days;
        } else if (people <= 6 && people > 4) {
            sum = (room == 1) ? 2500 * days : 3000 * days;
        }

        cout << "Do you want an addition of extra bed or any other services? Type 'yes' or 'no': ";
        cin >> add;
        double addf = 0;
        if (add == "yes") {
            addf = addition(days);
        }

        // Call payment function with additional information about room availability
        payment(sum, addf, firstName, lastName, address, email, phnum, room, people, day1, month1, year1, day2, month2, year2, days, isAvailable);

        cout << "Any special request? ";
        cin>> request>>request>>request;


    system ("PAUSE");
    system ("CLS");

        cout << "                                                  " << endl;
        cout << "Payment Details  "  << endl;
        cout << "                                                  " << endl;
        int amount, Cardnum;
        cout << "For Advance payment, Enter your Card number (10 digits): ";
        cin >> Cardnum;
        cout << "Enter the payment amount: PHP ";
        cin >> amount;
        cout << "                                                  " << endl;
        if (amount > 1000) {
            cout << "**Payment is successfully done**" << endl;
            cout << "                                                  " << endl;

             cout << "                                                  " << endl;
    cout << "Thank you for booking with us! Enjoy your stay!" << endl;
    cout << "---------------------------------------------------------------------------------------------------\n";
    cout << "IMPORTANT REMINDERS FOR YOUR STAY:\n";
    cout << "---------------------------------------------------------------------------------------------------\n";
    cout << "1. Please carry a valid ID for verification at the time of check-in.\n";
    cout << "2. Complimentary breakfast is served from 7:00 AM to 10:00 AM in the dining hall.\n";
    cout << "3. Room service is available 24/7. Dial '1' from your room phone to reach the service desk.\n";
    cout << "4. Your room's Wi-Fi password is provided at the front desk.\n";
    cout << "5. In case of any emergency, please contact the front desk immediately by dialing '0'.\n";
    cout << "---------------------------------------------------------------------------------------------------\n";
    cout << "                                                  " << endl;
    cout << "For more information, contact us at 02-211213 or visit our instagram @angcrilahgrandeluxehotel" << endl;

        } else {
            cout << "**Cannot be processed. Payment amount must be at least PHP 1000**" << endl;
        }

        cout << "Book Again? (yes/no): ";
        cin >> add;
    } while (add == "yes");

    return 0;
}

